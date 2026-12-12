# json_config tools

This directory contains the repository's configuration tools. Shared build and
maintenance tools live in [tools/kit][kit].

| File | Purpose | Documentation |
|---|---|---|
| [config_path.sh][config-path] | Sourceable Bash commands for selecting config search directories. | [Bash setup and commands][config-search] |
| [jcfggen.py][jcfggen] | Command-line JSON config generator and metadata listing. | [Config generation][generation] |
| [jcfg.py][jcfg-engine] | Python engine that resolves jcfg sections into application JSON in memory. | [Python API][python-api] |
| [jcfg_build.py][jcfg-build] | Utility called by CMake to manage generation plans, output ownership, and successful build records. | [Build integration][build-integration] |

Run the generator from the repository root:

```bash
python3 tools/json_config/jcfggen.py --help
```

[kit]: ../kit/README.md
[config-path]: config_path.sh
[config-search]: ../../docs/json_config/app_config_binding.md#selecting-search-directories-in-bash
[jcfggen]: jcfggen.py
[generation]: ../../docs/json_config/config_generation.md
[jcfg-engine]: jcfg.py
[python-api]: ../../docs/json_config/config_generation.md#python-api
[jcfg-build]: jcfg_build.py
[build-integration]: ../../docs/json_config/build_system_integration.md
