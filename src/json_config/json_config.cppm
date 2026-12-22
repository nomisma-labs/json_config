// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

module;

#include "nlohmann_json.h"

export module nom.json_config;

import std;

export import nom.config_types;
export import :mapping;
export import :raw_config;
export import :runtime;

export namespace nom::jcfg
{
    namespace detail
    {
        template <typename Config>
        Config map_loaded_config(const nlohmann::json& document, const config_location& location, bool check_config)
        {
            try
            {
                return document.template get<Config>();
            }
            catch (const std::bad_alloc&)
            {
                throw;
            }
            catch (const nlohmann::json::out_of_range& error)
            {
                // Only a missing key in the implicit {} means lookup left us without a usable source.
                if (check_config && location.source == config_source::hard_wired && document.empty() && error.id == 403)
                {
                    throw config_error(config_stage::location,
                                       "no config file found and C++ defaults are insufficient. "
                                       "Use --config FILE or set NOM_CONFIG_DIR.");
                }
                throw config_error(config_stage::mapping, error.what(), location.path);
            }
            catch (const std::exception& error)
            {
                throw config_error(config_stage::mapping, error.what(), location.path);
            }
        }

        // NOM_JCONFIG supplies nlohmann::json; these helpers only handle presence.
        template <typename Json, typename Value>
        void read_member(const Json& document, const char* name, Value& destination)
        {
            document.at(name).get_to(destination);
        }

        template <typename Json, typename Value>
        void read_member(const Json& document, const char* name, cfg_defaulted<Value>& destination)
        {
            if (const auto found = document.find(name); found != document.end())
            {
                found->get_to(destination);
            }
        }

        template <typename Json, typename Value>
        void read_member(const Json& document, const char* name, std::optional<Value>& destination)
        {
            const auto found = document.find(name);
            if (found == document.end())
            {
                return;
            }
            if (found->is_null())
            {
                destination.reset();
            }
            else
            {
                if (!destination)
                {
                    destination.emplace();
                }
                found->get_to(*destination);
            }
        }
    } // namespace detail

    template <typename Config> struct loaded_config
    {
        Config value;
        config_location location;
    };

    template <typename Config>
    void print_config_check(std::ostream& output,
                            const loaded_config<Config>& loaded,
                            config_check_mode mode = config_check_mode::full)
    {
        if (mode == config_check_mode::silent)
        {
            output << "OK\n";
            return;
        }

        std::string document;
        try
        {
            document = nlohmann::json(loaded.value).dump(4);
        }
        catch (const std::bad_alloc&)
        {
            throw;
        }
        catch (const std::exception& error)
        {
            const config_error failure(config_stage::mapping, error.what(), loaded.location.path);
            if (mode == config_check_mode::full)
            {
                throw config_error(failure, loaded.location.search_details);
            }
            throw failure;
        }
        if (mode == config_check_mode::full)
        {
            if (!loaded.location.search_details.empty())
            {
                output << "Config lookup:\n" << loaded.location.search_details;
            }
            output << "Config OK (" << loaded.location.source << ')';
            if (loaded.location.path)
            {
                output << ": " << loaded.location.path->string();
            }
            output << "\nConfiguration:\n";
        }
        output << document << '\n';
    }

    namespace detail
    {
        template <typename Config>
        Config load_config_value(const config_options& options,
                                 const environment_lookup& environment,
                                 const config_location& location)
        {
            static_assert(
                requires(const Config& value) {
                    { value.validate() } -> std::same_as<std::expected<void, std::string>>;
                }, "The root config must provide validate() const returning std::expected<void, std::string>");

            auto document = read_config(location);
            substitute_runtime_variables(document, environment, location);
            if (location.source == config_source::hard_wired && !options.overrides.empty())
            {
                // C++ defaults provide the existing JSON targets for hard-wired overrides.
                auto initial = map_loaded_config<Config>(document, location, options.check_config);
                try
                {
                    document = initial;
                }
                catch (const std::bad_alloc&)
                {
                    throw;
                }
                catch (const std::exception& error)
                {
                    throw config_error(config_stage::mapping, error.what(), location.path);
                }
            }
            apply_config_overrides(
                document,
                options.overrides,
                [](const nlohmann::json& candidate) { (void)candidate.template get<Config>(); },
                location);
            auto value = map_loaded_config<Config>(document, location, options.check_config);
            std::expected<void, std::string> validation;
            try
            {
                validation = std::as_const(value).validate();
            }
            catch (const std::bad_alloc&)
            {
                throw;
            }
            catch (const std::exception& error)
            {
                throw config_error(config_stage::validation, error.what(), location.path);
            }
            if (!validation)
            {
                throw config_error(config_stage::validation, validation.error(), location.path);
            }
            return value;
        }
    } // namespace detail

    template <typename Config>
    loaded_config<Config> load_config(const config_options& options = {},
                                      const environment_lookup& environment = process_environment)
    {
        auto location = locate_config(options, environment);
        try
        {
            return {detail::load_config_value<Config>(options, environment, location), std::move(location)};
        }
        catch (const config_error& error)
        {
            throw config_error(error, location.search_details);
        }
    }

    template <typename Config>
    void print_config_check(std::ostream& output,
                            config_options options,
                            const environment_lookup& environment = process_environment)
    {
        options.check_config = true;
        print_config_check(output, load_config<Config>(options, environment), options.check_mode);
    }
} // namespace nom::jcfg
