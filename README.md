# myproject

A modern C++ project.

<!-- TEMPLATE:BEGIN -->
## Using this template

Click **Use this template** on GitHub to create a new repository.

On the first push to `main`, the `.github/workflows/template-init.yml`
workflow runs and rewrites the hardcoded names (`myproject`, `mylib`,
`myapp`) and file paths to match your new repository. The project name is
derived from the repository name (sanitized to a valid C identifier). The
workflow then deletes itself, `init.sh`, and this template section, and
commits the result.

To override the derived values, run the workflow manually from the
**Actions** tab (`Template init` → `Run workflow`) with inputs: `project`,
`lib`, `app`, `namespace`, `description`.

### Manual init (local)

```sh
./init.sh --project awesome --lib awesome --app awesome_cli --namespace aw \
          --description "Awesome thing"
```

`init.sh` deletes itself when done.
<!-- TEMPLATE:END -->

## Build

```sh
cmake --preset linux-debug
cmake --build --preset linux-debug
ctest --preset linux-debug
```

Available presets: `{linux,macos,windows}-{debug,release,relwithdebinfo}`,
plus `*-asan` and `linux-tsan`. Requires vcpkg at `$HOME/vcpkg` (Linux/macOS)
or `%USERPROFILE%\vcpkg` (Windows).

## Layout

```
include/mylib/   public headers
src/             library + executable sources
tests/           Catch2 tests
```
