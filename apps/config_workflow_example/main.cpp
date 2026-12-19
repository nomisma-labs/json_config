// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <json_config/config.h>

import std;

import nom.json_config;

namespace example
{
    using namespace nom::cfg_types;

    struct app_config
    {
        cfg_defaulted<cfg_string> endpoint{"https://example.test/feed"};
        cfg_defaulted<cfg_int> timeout_s{10};
        cfg_defaulted<cfg_bool> enabled{true};
        cfg_optional<cfg_string> interface_name;

        std::expected<void, std::string> validate() const
        {
            if (endpoint->empty() || *timeout_s <= 0)
            {
                return std::unexpected("endpoint must be nonempty and timeout_s must be positive");
            }
            return {};
        }
    };

    NOM_JCONFIG(app_config, endpoint, timeout_s, enabled, interface_name)
} // namespace example

int main(int argc, char** argv)
{
    try
    {
        const auto arguments = nom::jcfg::parse_config_arguments(argc, argv, NOM_CONFIG_KEY_VALUE);
        if (arguments.help)
        {
            std::cout << "Usage: config_workflow_example [options]\n";
            nom::jcfg::print_config_help(std::cout);
            return 0;
        }
        if (!arguments.remaining_arguments.empty())
        {
            std::cerr << "Usage: config_workflow_example [options]\n";
            nom::jcfg::print_config_help(std::cerr);
            return 1;
        }
        if (arguments.options.check_config)
        {
            nom::jcfg::print_config_check<example::app_config>(std::cout, arguments.options);
            return 0;
        }

        const auto load_config = [&]
        {
            auto loaded = nom::jcfg::load_config<example::app_config>(arguments.options);
            std::cout << "Config OK (" << nom::jcfg::config_source_name(loaded.location.source) << ')';
            if (loaded.location.path)
            {
                std::cout << ": " << loaded.location.path->string();
            }
            std::cout << '\n';
            return std::move(loaded.value);
        };
        const auto config = load_config();
        // Real application services would be initialized here using config.
        std::cout << "Application initialized; timeout: " << *config.timeout_s << " seconds\n";
        return 0;
    }
    catch (const nom::jcfg::config_error& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
