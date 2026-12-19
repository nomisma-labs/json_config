// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include "app_arguments.h"

#include <json_config/config.h>

import std;

import nom.json_config;

namespace example
{
    struct app_config
    {
        nom::cfg_defaulted<nom::cfg_string> greeting{"Hello"};

        std::expected<void, std::string> validate() const
        {
            if (greeting->empty())
            {
                return std::unexpected("greeting must not be empty");
            }
            return {};
        }
    };

    NOM_JCONFIG(app_config, greeting)
} // namespace example

int main(int argc, char** argv)
{
    try
    {
        const auto arguments = nom::jcfg::parse_config_arguments(argc, argv, NOM_CONFIG_KEY_VALUE);
        // TODO: think how to make this case simpler - there are too many questions to this workflow. I understand the
        // complexity of parsing extra argument, but this still looks too messy (e.g. --help handling)
        const auto app = example::parse_app_arguments(arguments.remaining_arguments, arguments.help);
        if (app.help)
        {
            return 0;
        }

        if (arguments.options.check_config)
        {
            nom::jcfg::print_config_check<example::app_config>(std::cout, arguments.options);
            return 0;
        }

        const auto load_config = [&]
        {
            auto loaded = nom::jcfg::load_config<example::app_config>(arguments.options);
            return std::move(loaded.value);
        };
        const auto config = load_config();
        if (app.verbose)
        {
            std::cout << "Greeting count: " << app.count << '\n';
        }
        for (int index = 0; index < app.count; ++index)
        {
            std::cout << *config.greeting << ", " << app.name << "!\n";
        }
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
