#!/usr/bin/env bash
# One-shot template initializer. Run once after cloning, then it deletes itself.
set -euo pipefail

PROJECT=""
LIB=""
APP=""
NAMESPACE=""
DESCRIPTION="A modern C++ project"

usage() {
    cat <<EOF
Usage: $0 --project NAME [options]

Required:
  --project NAME       Project name (used for CMake project() and vcpkg.json)

Options:
  --lib NAME           Library target name           (default: <project>)
  --app NAME           Executable target name        (default: <project>_app)
  --namespace NAME     C++ namespace for the library (default: <lib>)
  --description TEXT   Project description           (default: "$DESCRIPTION")
  -h, --help           Show this help

Example:
  $0 --project awesome --lib awesome --app awesome_cli --namespace aw
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --project)     PROJECT="$2"; shift 2 ;;
        --lib)         LIB="$2"; shift 2 ;;
        --app)         APP="$2"; shift 2 ;;
        --namespace)   NAMESPACE="$2"; shift 2 ;;
        --description) DESCRIPTION="$2"; shift 2 ;;
        -h|--help)     usage; exit 0 ;;
        *) echo "Unknown option: $1" >&2; usage; exit 1 ;;
    esac
done

if [[ -z "$PROJECT" ]]; then
    echo "error: --project is required" >&2
    usage
    exit 1
fi

LIB="${LIB:-$PROJECT}"
APP="${APP:-${PROJECT}_app}"
NAMESPACE="${NAMESPACE:-$LIB}"

ident_re='^[A-Za-z_][A-Za-z0-9_]*$'
for v in PROJECT LIB APP NAMESPACE; do
    if [[ ! "${!v}" =~ $ident_re ]]; then
        echo "error: $v='${!v}' is not a valid C++/CMake identifier" >&2
        exit 1
    fi
done

ROOT="$(cd "$(dirname "$0")" && pwd)"
cd "$ROOT"

echo "Initializing template:"
echo "  project     = $PROJECT"
echo "  library     = $LIB"
echo "  executable  = $APP"
echo "  namespace   = $NAMESPACE"
echo "  description = $DESCRIPTION"

# Files to rewrite. Avoid build/, .git/, and this script itself.
mapfile -t FILES < <(git ls-files 2>/dev/null | grep -v '^init\.sh$' || \
    find . -type f \
        -not -path './.git/*' \
        -not -path './build/*' \
        -not -name 'init.sh' \
        -printf '%P\n')

sed_i() {
    # Portable in-place sed (GNU + BSD).
    if sed --version >/dev/null 2>&1; then
        sed -i "$@"
    else
        sed -i '' "$@"
    fi
}

for f in "${FILES[@]}"; do
    [[ -f "$f" ]] || continue
    sed_i \
        -e "s/myproject/${PROJECT}/g" \
        -e "s/mylib/${LIB}/g" \
        -e "s/myapp/${APP}/g" \
        -e "s/namespace mylib/namespace ${NAMESPACE}/g" \
        -e "s/mylib::/${NAMESPACE}::/g" \
        "$f"
done

# Fix description separately (may contain spaces/special chars) and strip
# the template-only block from README.md.
python3 - "$DESCRIPTION" <<'PY'
import sys, re, pathlib
desc = sys.argv[1]

p = pathlib.Path("CMakeLists.txt")
txt = p.read_text()
txt = re.sub(r'DESCRIPTION "[^"]*"', f'DESCRIPTION "{desc}"', txt, count=1)
p.write_text(txt)

readme = pathlib.Path("README.md")
if readme.exists():
    txt = readme.read_text()
    txt = re.sub(
        r'<!-- TEMPLATE:BEGIN -->.*?<!-- TEMPLATE:END -->\n?',
        '',
        txt,
        flags=re.DOTALL,
    )
    # Replace the first paragraph description line.
    txt = re.sub(r'^A modern C\+\+ project\.$', desc + '.', txt, count=1, flags=re.MULTILINE)
    readme.write_text(txt)
PY

# Rename files/directories.
if [[ -d "include/mylib" ]]; then
    mv "include/mylib" "include/${LIB}"
fi
if [[ -f "include/${LIB}/mylib.hpp" ]]; then
    mv "include/${LIB}/mylib.hpp" "include/${LIB}/${LIB}.hpp"
fi
if [[ -f "src/mylib.cpp" ]]; then
    mv "src/mylib.cpp" "src/${LIB}.cpp"
fi
if [[ -f "tests/test_mylib.cpp" ]]; then
    mv "tests/test_mylib.cpp" "tests/test_${LIB}.cpp"
fi

# The sed pass rewrote includes like "mylib/mylib.hpp" → "${LIB}/${LIB}.hpp",
# which matches the new file layout.

echo "Done. Removing init.sh."
rm -- "$0"

if [[ -d .git ]]; then
    echo "Tip: commit the templatized tree with:"
    echo "  git add -A && git commit -m 'chore: initialize from template'"
fi
