# json_config

<!-- repo-description:begin -->
**json_config** is Nomisma's JSON configuration framework for C++ applications.
It loads settings into typed C++ structures, validates them before application
startup, and generates configuration variants from structured configs.
<!-- repo-description:end -->

Start with the [introduction][intro]: create a config file,
build and load it in your app, then explore structured configs and variants.

## Build

The C++ library uses named modules and `import std`. The supported toolchain uses
CMake 4.4.x, Ninja, GCC 16 or Clang 22, and libstdc++ 16 module sources. Follow the
[toolchain setup][toolchain] for compiler and dependency installation.
The `dev` preset uses GCC 16.

Initialize dependencies, then build the library and examples and run the fast tests:

```bash
git submodule update --init --recursive
cmake --workflow --preset dev
```

Executables are written to `build/dev/bin/`. For a fresh build with all tests,
including integration tests, run `./bootstrap.sh complete`; it recreates
`build/complete/` and runs the repository checks. The
[build guide][build] covers incremental builds, other presets,
installation, and validation across toolchains. For using `json_config` from
another project, the [consumer example][consumer]
covers source and installed-package integration, including module setup.

## Docs

The [framework documentation][json-config] is the main reference.
Choose a guide according to what you want to do:

| Task | Guide |
|---|---|
| Select configs, use environment variables, or override values | [Loading and application integration][binding] |
| Define C++ config types, defaults, and validation | [JSON/C++ mapping][mapping] |
| Generate, test, and install configs through CMake | [Build integration][build-integration] |
| Compose structured configs and define variants | [jcfg language][jcfg] |
| Generate JSON files or inspect available sections | [Config generation][generation] |

Runnable examples include their own build, usage, and test instructions:

- [config_workflow_example][workflow-example]: the full generation, loading, validation, and installation workflow.
- [config_args_example][args-example]: ordinary JSON and application arguments alongside config options.
- [md_capture][md-capture]: a larger configuration with shared fragments and several variants.

See the [tools overview][tools] for the generator, reusable
Python engine, build utility, and shell helpers. Release changes are recorded in
[CHANGELOG.md][changelog]; implementation status, planned work, and open decisions
are in [TODO.md][todo].

## Platform context

`json_config` uses Nomisma's shared build kit, maintained in `cmake_template`.
The [platform documentation][kit] describes the general build and
repository rules. Contributors can use the [conventions][conventions]
and [recipes for adding libraries, apps, tests, and dependencies][guide].

The `base` library supplies the format-independent configuration types;
nlohmann/json provides JSON mapping, and Boost.Program_options supports argument
parsing. See the [mapping implementation notes][nlohmann-implementation]
for those boundaries. [toml_config][toml-config] is
the related TOML configuration project.

Instructions for automated contributors are in [AGENTS.md][agents].

## License

This project is licensed under [MIT][license]. Copyright belongs to Alexey Tkachenko.
The synchronized build kit retains its [MIT notice][mit]; third-party
dependencies retain their own licenses.

[intro]: docs/json_config/intro.md
[toolchain]: docs/kit/build.md#toolchain
[build]: docs/kit/build.md
[consumer]: tests/integration/library_usage/README.md
[json-config]: docs/json_config/README.md
[binding]: docs/json_config/app_config_binding.md
[mapping]: docs/json_config/json_cpp_mapping.md
[build-integration]: docs/json_config/build_system_integration.md
[jcfg]: docs/json_config/jcfg.md
[generation]: docs/json_config/config_generation.md
[workflow-example]: apps/config_workflow_example/README.md
[args-example]: apps/config_args_example/README.md
[md-capture]: apps/md_capture/README.md
[tools]: tools/json_config/README.md
[changelog]: CHANGELOG.md
[todo]: TODO.md
[kit]: docs/kit/README.md
[conventions]: docs/kit/conventions.md
[guide]: docs/kit/howto.md
[nlohmann-implementation]: docs/json_config/nlohmann_implementation.md
[toml-config]: https://github.com/nomisma-labs/toml_config
[agents]: AGENTS.md
[license]: LICENSE
[mit]: cmake/kit/LICENSE
