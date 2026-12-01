// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <json_config/config.h>

#include <catch2/catch_test_macros.hpp>

import std;
import nom.json_config;

namespace config_path_test
{
    struct capture_config
    {
        nom::config_path destination;
    };

    NOM_JCONFIG(capture_config, destination)
} // namespace config_path_test

TEST_CASE("JSON path fields use the C++ home-prefix expansion")
{
    const std::string spelling = "~//capture/../trades/";
    const nom::config_path expected{spelling};
    const nlohmann::json input = {{"destination", spelling}};
    const auto config = input.get<config_path_test::capture_config>();
    REQUIRE(config.destination.path == expected.path);
    const nlohmann::json written = config;
    REQUIRE(written.at("destination") == expected.path);
}

TEST_CASE("An unknown account spelling survives a JSON round-trip")
{
    const nlohmann::json input = "~no-such-nomisma-test-account/capture";
    const auto path = input.get<nom::config_path>();
    const nlohmann::json written = path;
    REQUIRE(written == input);
}

TEST_CASE("A non-string JSON value leaves an existing configuration path intact")
{
    nom::config_path path{"capture/original.gz"};
    const nlohmann::json invalid = 17;
    REQUIRE_THROWS_AS(invalid.get_to(path), nlohmann::json::type_error);
    const std::string& value = path;
    REQUIRE(value == "capture/original.gz");
}
