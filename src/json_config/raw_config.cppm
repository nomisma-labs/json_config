// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

module;

#include "nlohmann_json.h"

export module nom.json_config:raw_config;

import std;

export namespace nom::jcfg
{
    // Preserve a JSON section until its owner selects the concrete configuration type.
    struct raw_config
    {
        nlohmann::json config = nlohmann::json::object();

        template <typename ConcreteConfig> ConcreteConfig get() const
        {
            return config.get<ConcreteConfig>();
        }

        friend std::true_type nom_config_type(raw_config*)
        {
            return {};
        }

        friend void to_json(nlohmann::json& document, const raw_config& value)
        {
            document = value.config;
        }

        friend void from_json(const nlohmann::json& document, raw_config& value)
        {
            value.config = document;
        }
    };
} // namespace nom::jcfg
