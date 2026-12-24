# JSON configuration documentation

<!-- SPDX-FileCopyrightText: 2026 Alexey Tkachenko -->
<!-- SPDX-License-Identifier: MIT -->

An application can start with one JSON file. The
[C++ loader](src/json_config/config_loader.cpp) selects the file, applies runtime overrides
and maps the settings into a configuration the application validates. When several variants
share settings, the [jcfg generator](tools/json_config/jcfggen.py) produces ordinary JSON
files for the same loader.

## Proposed reading order

| Topic | Question to answer | Starting points |
| --- | --- | --- |
| [First configuration](#first-configuration) | How do I load a JSON file in a C++ application? | [Overview](README.md), [First steps](docs/json_config/intro.md), [Framework guide](docs/json_config/README.md) |
| [Application startup](#application-startup) | Which file and values will the application use, and what can fail before startup? | [Lookup and overrides](docs/json_config/app_config_binding.md), [Typed settings](docs/json_config/json_cpp_mapping.md) |
| [Generating variants](#generating-variants) | How do I reuse common settings and produce a separate JSON file for each variant? | [jcfg language](docs/json_config/jcfg.md), [Generator](docs/json_config/config_generation.md), [Tools](tools/json_config/README.md) |
| [Build and distribution](#build-and-distribution) | How do I build, test and install configurations or consume the library from another project? | [CMake integration](docs/json_config/build_system_integration.md), [Consumer tests](tests/integration/library_usage/README.md) |
| [Runnable examples](#runnable-examples) | Which example matches the way my application starts? | [Command-line arguments](apps/config_args_example/README.md), [Full workflow](apps/config_workflow_example/README.md), [Nested settings](apps/md_capture/README.md) |
| [Implementation status](#implementation-status) | Which features are available and which are still under discussion? | [Status and proposals](TODO.md) |

For release notes and contributor instructions, see
[Repository reference](#repository-reference). The [shared kit](#shared-kit) covers
building, testing and maintaining a Nomisma project.

## Proposed changes to the structure

- Add a short section on [raw_config](src/json_config/raw_config.cppm) to the
  [mapping guide](docs/json_config/json_cpp_mapping.md). Show when a component selects the
  concrete type and who validates the section after conversion.
- Point the
  [collection walkthrough](docs/json_config/build_system_integration.md#collection) at the
  [runnable capture example](apps/md_capture/README.md) so readers can follow its directory
  layout directly.

## Current table of contents

Each document appears under one topic. Its section links follow the original order and
nesting.

### First configuration

#### [json_config](README.md)

Introduces the library and its examples. Start here to build the project or choose a guide
for a specific task.

- [Build](README.md#build)
- [Docs](README.md#docs)
- [Platform context](README.md#platform-context)
- [License](README.md#license)

#### [Documentation](docs/README.md)

Points to the introductory walkthrough, the configuration reference and the shared build
guides.

#### [Introduction to json_config](docs/json_config/intro.md)

Follows one settings file from the application directory to a C++ object. Try a timeout
override and check the result before starting the application.

- [Beginner introduction](docs/json_config/intro.md#beginner-introduction)
  - [Build and collection](docs/json_config/intro.md#build-and-collection)
- [Enabling configuration in your app](docs/json_config/intro.md#enabling-configuration-in-your-app)
  - [1. Define the config file](docs/json_config/intro.md#1-define-the-config-file)
  - [2. Build and select the config](docs/json_config/intro.md#2-build-and-select-the-config)
  - [3. Map and use the config in C++](docs/json_config/intro.md#3-map-and-use-the-config-in-c)
- [Advanced use : Structured configs and variants](docs/json_config/intro.md#advanced-use--structured-configs-and-variants)
  - [Config generation](docs/json_config/intro.md#config-generation)

#### [JSON application config library](docs/json_config/README.md)

Maps the framework into generation, build integration, loading and mapping. Use the links to
find the implementation notes and examples for each stage.

- [Implementation notes](docs/json_config/README.md#implementation-notes)
- [Learning by example](docs/json_config/README.md#learning-by-example)

### Application startup

#### [App/Config binding](docs/json_config/app_config_binding.md)

Details file search order, environment substitution, command-line overrides and the fallback
to C++ defaults. Use the check modes to inspect the selected configuration without running
the application.

- [Config resolution](docs/json_config/app_config_binding.md#config-resolution)
  - [Selecting search directories in Bash](docs/json_config/app_config_binding.md#selecting-search-directories-in-bash)
- [Loading and overrides](docs/json_config/app_config_binding.md#loading-and-overrides)
  - [Runtime overrides](docs/json_config/app_config_binding.md#runtime-overrides)
- [Application integration](docs/json_config/app_config_binding.md#application-integration)
  - [Check output](docs/json_config/app_config_binding.md#check-output)
- [Hard-wired config](docs/json_config/app_config_binding.md#hard-wired-config)

#### [JSON/C++ mapping](docs/json_config/json_cpp_mapping.md)

Shows how to map fields and enums, choose required, defaulted or optional members, and
decide which checks belong in application validation.

- [Declaring a config](docs/json_config/json_cpp_mapping.md#declaring-a-config)
- [Required, defaulted, and optional fields](docs/json_config/json_cpp_mapping.md#required-defaulted-and-optional-fields)
- [Enum mapping](docs/json_config/json_cpp_mapping.md#enum-mapping)
- [Validation boundaries](docs/json_config/json_cpp_mapping.md#validation-boundaries)

#### [Implementation details using nlohmann/json](docs/json_config/nlohmann_implementation.md)

Explains how converters preserve nested defaults, handle null values and reject numeric
conversions that would lose information. Consult it when adding a custom type or tracing a
mapping error.

- [Overview of nlohmann/json facilities](docs/json_config/nlohmann_implementation.md#overview-of-nlohmannjson-facilities)
- [Config-enabled types](docs/json_config/nlohmann_implementation.md#config-enabled-types)
- [Mapping and custom converters](docs/json_config/nlohmann_implementation.md#mapping-and-custom-converters)
- [Default and optional wrappers](docs/json_config/nlohmann_implementation.md#default-and-optional-wrappers)
- [Object shape and nested defaults](docs/json_config/nlohmann_implementation.md#object-shape-and-nested-defaults)
- [Value conversion](docs/json_config/nlohmann_implementation.md#value-conversion)

### Generating variants

#### [jcfg - a structural configuration language](docs/json_config/jcfg.md)

Builds a market data configuration from shared fragments and inherited sections. Compare the
input and output files to see how imports, deletion and replacement interact.

- [Objective](docs/json_config/jcfg.md#objective)
- [Basic conventions](docs/json_config/jcfg.md#basic-conventions)
- [Motivating example](docs/json_config/jcfg.md#motivating-example)
- [Structure of jcfg file](docs/json_config/jcfg.md#structure-of-jcfg-file)
- [Define basic jcfg mechanisms](docs/json_config/jcfg.md#define-basic-jcfg-mechanisms)
  - [In-place config with an explicit output name](docs/json_config/jcfg.md#in-place-config-with-an-explicit-output-name)
  - [Import a JSON config](docs/json_config/jcfg.md#import-a-json-config)
  - [Import a fragment of a JSON file](docs/json_config/jcfg.md#import-a-fragment-of-a-json-file)
  - [Output filenames: default, inherited and explicit](docs/json_config/jcfg.md#output-filenames-default-inherited-and-explicit)
  - [Extend a section](docs/json_config/jcfg.md#extend-a-section)
  - [Merge inherited and local parameters](docs/json_config/jcfg.md#merge-inherited-and-local-parameters)
  - [Merge several JSON files into an extended section](docs/json_config/jcfg.md#merge-several-json-files-into-an-extended-section)
  - [Delete a key and override a value](docs/json_config/jcfg.md#delete-a-key-and-override-a-value)
  - [Override with imported content](docs/json_config/jcfg.md#override-with-imported-content)
  - [Complete example](docs/json_config/jcfg.md#complete-example)
- [Advanced jcfg generation topics](docs/json_config/jcfg.md#advanced-jcfg-generation-topics)
- [Runtime value overrides](docs/json_config/jcfg.md#runtime-value-overrides)
  - [Types of overrides](docs/json_config/jcfg.md#types-of-overrides)

#### [Config generation](docs/json_config/config_generation.md)

Shows how to discover sections, generate selected outputs and resolve settings in memory
through Python. Explains how the generator reports conflicting outputs and invalid inputs.

- [Inputs and outputs](docs/json_config/config_generation.md#inputs-and-outputs)
- [Command line](docs/json_config/config_generation.md#command-line)
- [Resolution and errors](docs/json_config/config_generation.md#resolution-and-errors)
- [Python API](docs/json_config/config_generation.md#python-api)
- [Tests](docs/json_config/config_generation.md#tests)

#### [json_config tools](tools/json_config/README.md)

Identifies the shell helpers, command-line generator, Python engine and build utility. Use
it to find the tool responsible for a particular step.

### Build and distribution

#### [Build system integration](docs/json_config/build_system_integration.md)

Explains how CMake collects application files and when it generates variants. Use it to
register generation and validation targets, clean stale output or choose what to install.

- [Collection](docs/json_config/build_system_integration.md#collection)
- [Registering generation](docs/json_config/build_system_integration.md#registering-generation)
- [Build sequence](docs/json_config/build_system_integration.md#build-sequence)
- [Repository-wide config target](docs/json_config/build_system_integration.md#repository-wide-config-target)
- [Testing generated configs](docs/json_config/build_system_integration.md#testing-generated-configs)
- [Cleaning build configs](docs/json_config/build_system_integration.md#cleaning-build-configs)
- [Installation and deployment](docs/json_config/build_system_integration.md#installation-and-deployment)

#### [Library consumer tests](tests/integration/library_usage/README.md)

Exercises the same C++ consumer against a source checkout and an installed package. It
checks generated settings, validation failures and compile-time rejection of unsupported
field types.

### Runnable examples

#### [config_args_example](apps/config_args_example/README.md)

Shows how the framework extracts configuration options and passes the remaining arguments to
the application's own parser. Try it with a plain JSON file.

- [Build](apps/config_args_example/README.md#build)
- [Config and application arguments](apps/config_args_example/README.md#config-and-application-arguments)
- [Run](apps/config_args_example/README.md#run)
- [Tests](apps/config_args_example/README.md#tests)

#### [config_workflow_example](apps/config_workflow_example/README.md)

Takes one application from a collected default file through generated variants, startup
checks and installation. Use it to reproduce the workflow in a new project.

- [Build](apps/config_workflow_example/README.md#build)
- [Config structure](apps/config_workflow_example/README.md#config-structure)
- [Run](apps/config_workflow_example/README.md#run)
- [Generated sections and CMake tests](apps/config_workflow_example/README.md#generated-sections-and-cmake-tests)
- [Install and run](apps/config_workflow_example/README.md#install-and-run)

#### [md_capture](apps/md_capture/README.md)

Simulates startup with a nested market data configuration. Compare the resolved connection,
subscription and logging settings across variants and trace validation errors to the field
that failed.

- [Build and run](apps/md_capture/README.md#build-and-run)
- [C++ mapping and validation](apps/md_capture/README.md#c-mapping-and-validation)
- [Tests](apps/md_capture/README.md#tests)

### Implementation status

#### [Implementation status and TODO](TODO.md)

Summarizes the implemented workflows and records open questions about application
initialization, user-local settings and command-line behavior.

- [Implementation status](TODO.md#implementation-status)
- [1. Review key source files and workflows](TODO.md#1-review-key-source-files-and-workflows)
- [2. Revisit application initialization](TODO.md#2-revisit-application-initialization)
  - [Current behavior and constraints to preserve](TODO.md#current-behavior-and-constraints-to-preserve)
  - [Proposal and open questions](TODO.md#proposal-and-open-questions)
- [3. Add a user-local config layer](TODO.md#3-add-a-user-local-config-layer)
- [4. Improve command-line usability](TODO.md#4-improve-command-line-usability)

### Repository reference

#### [Changelog](CHANGELOG.md)

Tracks changes to the generator, runtime loader and mapping rules. Read the upgrade notes
before switching versions.

- [Unreleased](CHANGELOG.md#unreleased)
- [0.11.0 - 2026-12-22](CHANGELOG.md#0110---2026-12-22)
- [0.10.0 - 2026-12-20](CHANGELOG.md#0100---2026-12-20)
- [0.9.4 - 2026-12-13](CHANGELOG.md#094---2026-12-13)
- [0.9.3 - 2026-12-09](CHANGELOG.md#093---2026-12-09)
- [0.9.2 - 2026-12-09](CHANGELOG.md#092---2026-12-09)
- [0.9.1 - 2026-12-02](CHANGELOG.md#091---2026-12-02)
- [0.9.0 - 2026-12-02](CHANGELOG.md#090---2026-12-02)
- [0.8.0 - 2026-12-02](CHANGELOG.md#080---2026-12-02)
- [0.7.3 - 2026-12-02](CHANGELOG.md#073---2026-12-02)
- [0.7.2 - 2026-11-24](CHANGELOG.md#072---2026-11-24)
- [0.7.1 - 2026-11-12](CHANGELOG.md#071---2026-11-12)
  - [Changed](CHANGELOG.md#changed)
- [0.7.0 - 2026-11-11](CHANGELOG.md#070---2026-11-11)
  - [Changed](CHANGELOG.md#changed-1)
- [0.6.0 - 2026-11-08](CHANGELOG.md#060---2026-11-08)
  - [Changed](CHANGELOG.md#changed-2)
  - [Upgrade](CHANGELOG.md#upgrade)
- [0.5.0 - 2026-11-07](CHANGELOG.md#050---2026-11-07)
  - [Added](CHANGELOG.md#added)
- [0.4.0 - 2026-11-06](CHANGELOG.md#040---2026-11-06)
  - [Added](CHANGELOG.md#added-1)
  - [Changed](CHANGELOG.md#changed-3)
- [0.3.0 - 2026-10-28](CHANGELOG.md#030---2026-10-28)
  - [Changed](CHANGELOG.md#changed-4)
- [0.2.1 - 2026-10-28](CHANGELOG.md#021---2026-10-28)
  - [Changed](CHANGELOG.md#changed-5)
- [0.2.0 - 2026-10-27](CHANGELOG.md#020---2026-10-27)
- [0.1.0 - 2026-10-15](CHANGELOG.md#010---2026-10-15)

#### [AGENTS.md](AGENTS.md)

Identifies which configuration types come from the base library and which conversions the
JSON adapter owns. It also sets the documentation requirements for example applications.

#### [CLAUDE.md](CLAUDE.md)

Directs Claude to the same repository instructions so contributors maintain one set of
rules.

### Shared kit

#### [Shared docs](docs/kit/README.md)

Indexes the guides shared across Nomisma projects. Start here for questions about the build
system or repository layout.

#### [Build](docs/kit/build.md)

Explains the toolchain, presets, tests and installation steps. Use it to reproduce a build
or investigate a failed check.

- [Commands](docs/kit/build.md#commands)
- [Toolchain](docs/kit/build.md#toolchain)
- [Python environment](docs/kit/build.md#python-environment)
  - [Native Python wheels](docs/kit/build.md#native-python-wheels)
- [Presets](docs/kit/build.md#presets)
- [Selecting apps by preset](docs/kit/build.md#selecting-apps-by-preset)
- [compile_commands.json](docs/kit/build.md#compile_commandsjson)
- [The CMake kit](docs/kit/build.md#the-cmake-kit)
- [Dependencies](docs/kit/build.md#dependencies)
- [App configuration collection](docs/kit/build.md#app-configuration-collection)
- [Modules](docs/kit/build.md#modules)
- [Tests](docs/kit/build.md#tests)
- [Install and use](docs/kit/build.md#install-and-use)
- [Versioning](docs/kit/build.md#versioning)
- [Checks and CI](docs/kit/build.md#checks-and-ci)
- [Git hooks](docs/kit/build.md#git-hooks)

#### [Conventions](docs/kit/conventions.md)

Sets the names and locations of C++ declarations, source files, modules and CMake targets.

- [C++ identifiers](docs/kit/conventions.md#c-identifiers)
- [Files, directories, includes, modules, tests](docs/kit/conventions.md#files-directories-includes-modules-tests)
- [CMake names](docs/kit/conventions.md#cmake-names)
- [Enforcement](docs/kit/conventions.md#enforcement)

#### [How to add code](docs/kit/howto.md)

Gives step-by-step instructions for adding code, dependencies and tests, then preparing a
release.

- [A library](docs/kit/howto.md#a-library)
- [A module](docs/kit/howto.md#a-module)
- [An app](docs/kit/howto.md#an-app)
- [A unit test suite](docs/kit/howto.md#a-unit-test-suite)
- [Library usage integration tests](docs/kit/howto.md#library-usage-integration-tests)
- [A Python package](docs/kit/howto.md#a-python-package)
- [A dependency](docs/kit/howto.md#a-dependency)
- [An experiment](docs/kit/howto.md#an-experiment)
- [A release](docs/kit/howto.md#a-release)

#### [CMake kit](cmake/kit/README.md)

Documents the CMake helpers and their arguments. Consult it when declaring targets or
exporting a package.

#### [tools/kit](tools/kit/README.md)

Lists the checks, Git hooks and maintenance scripts and explains when to run each one.

#### [Agent rules](docs/kit/agents.md)

Defines the common build, editing and verification rules that each repository imports into
its agent instructions.

- [Build and test](docs/kit/agents.md#build-and-test)
- [Layout](docs/kit/agents.md#layout)
- [Adding code](docs/kit/agents.md#adding-code)
- [Rules](docs/kit/agents.md#rules)

#### [New repos from the template](docs/kit/new_repo.md)

Walks maintainers through creating a project, choosing its license and synchronizing shared
files with the template.

- [How the feature works](docs/kit/new_repo.md#how-the-feature-works)
- [One-time setup](docs/kit/new_repo.md#one-time-setup)
- [Creating a repo](docs/kit/new_repo.md#creating-a-repo)
- [Licensing](docs/kit/new_repo.md#licensing)
  - [Test creation locally](docs/kit/new_repo.md#test-creation-locally)
- [Per-repo settings](docs/kit/new_repo.md#per-repo-settings)
- [Keeping repos in sync](docs/kit/new_repo.md#keeping-repos-in-sync)

#### [License choices](tools/kit/licenses/README.md)

Explains which notices apply to the shared kit and project code. Check the
[project policy](project_license.json) and [repository license](LICENSE) for this checkout.
