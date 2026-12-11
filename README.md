# Code4hep: Collider Optimization Development Environment for High Energy Physics

## Development with Spack

The `c4h-full` container image (`ghcr.io/code4hep/c4h-full`) contains Code4hep
and all its dependencies installed with Spack, plus the commands from
[c4h-common](https://github.com/code4hep/c4h-common):

```bash
c4hinit <area> [--fork <user>] [--branch <ref>]
cd <area>
c4henv
c4hbuild
c4htest
```

`c4hinit` creates a development area in which Code4hep is built from local
sources (with `spack develop`) on top of the installed release; `c4henv` (bash or
tcsh) sets up the run-time environment, `c4hbuild` builds the area, and `c4htest`
runs the tests. After editing the sources, run `c4hbuild` and `c4htest` again.
See the c4h-common README for details, e.g. for developing Stitched as well.

## Continuous integration

`.github/workflows/ci.yaml` runs on every push and pull request in the
`c4h-full` container; in forks, it only runs when started by hand (Actions tab,
"Run workflow"). For a pull request, the latest commit of the pull request
branch is merged into the latest commit of the branch the pull request targets
(normally `main`) in code4hep/Code4hep, both fetched when the run starts, so that
newer commits on the target branch are always included; a merge conflict fails
the run.

- `build-test` builds Code4hep from the checked-out sources with `c4hinit` and
  runs `ctest`.
- `static-analysis` builds the same way and runs `c4htidy --check` and
  `c4hformat --check` with the project's `.clang-tidy` and `.clang-format`: for a
  pull request on the files it changes, otherwise on all files. Locally, run
  `c4htidy` and `c4hformat` in a development area to apply the fixes before
  committing.
