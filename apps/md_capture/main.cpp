// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include <json_config/config.h>

import std;

import nom.json_config;

namespace md_capture
{
    using namespace nom::cfg_types;

    struct log_config
    {
        cfg_string level;
        cfg_optional<cfg_string> file;

        std::expected<void, std::string> validate() const
        {
            static constexpr std::array<std::string_view, 7> levels{
                "trace", "debug", "info", "warn", "error", "critical", "off"};
            if (std::ranges::find(levels, level) == levels.end())
            {
                return std::unexpected("/level must be trace, debug, info, warn, error, critical or off");
            }
            if (file && file->empty())
            {
                return std::unexpected("/file must be nonempty when provided");
            }
            return {};
        }
    };

    NOM_JCONFIG(log_config, level, file)

    struct snapshot_config
    {
        cfg_string address;

        std::expected<void, std::string> validate() const
        {
            if (address.empty())
            {
                return std::unexpected("/address must be nonempty");
            }
            return {};
        }
    };

    NOM_JCONFIG(snapshot_config, address)

    struct connection_config
    {
        snapshot_config snapshot;
        cfg_string address;
        cfg_defaulted<cfg_int> timeout_s{5};

        std::expected<void, std::string> validate() const
        {
            if (address.empty())
            {
                return std::unexpected("/address must be nonempty");
            }
            if (const auto result = snapshot.validate(); !result)
            {
                return std::unexpected("/snapshot" + result.error());
            }
            if (*timeout_s <= 0)
            {
                return std::unexpected("/timeout_s must be positive");
            }
            return {};
        }
    };

    NOM_JCONFIG(connection_config, snapshot, address, timeout_s)

    struct subscription_config
    {
        cfg_vector<cfg_string> symbols;
        cfg_vector<cfg_string> channels;

        std::expected<void, std::string> validate() const
        {
            const auto empty = [](const cfg_string& value) { return value.empty(); };
            if (symbols.empty() || std::ranges::any_of(symbols, empty))
            {
                return std::unexpected("/symbols must contain nonempty symbols");
            }
            if (channels.empty() || std::ranges::any_of(channels, empty))
            {
                return std::unexpected("/channels must contain nonempty channels");
            }
            return {};
        }
    };

    NOM_JCONFIG(subscription_config, symbols, channels)

    struct md_log_config
    {
        cfg_string file;

        std::expected<void, std::string> validate() const
        {
            if (file.empty())
            {
                return std::unexpected("/file must be nonempty");
            }
            return {};
        }
    };

    NOM_JCONFIG(md_log_config, file)

    struct app_config
    {
        log_config log;
        connection_config connection;
        subscription_config subscription;
        md_log_config md_log;

        std::expected<void, std::string> validate() const
        {
            if (const auto result = connection.validate(); !result)
            {
                return std::unexpected("/connection" + result.error());
            }
            if (const auto result = subscription.validate(); !result)
            {
                return std::unexpected("/subscription" + result.error());
            }
            if (const auto result = log.validate(); !result)
            {
                return std::unexpected("/log" + result.error());
            }
            if (const auto result = md_log.validate(); !result)
            {
                return std::unexpected("/md_log" + result.error());
            }
            return {};
        }
    };

    NOM_JCONFIG(app_config, log, connection, subscription, md_log)

    void print_capture_settings(const app_config& config)
    {
        std::cout << "Stream: " << config.connection.address << '\n'
                  << "Snapshot: " << config.connection.snapshot.address << '\n'
                  << "Timeout: " << *config.connection.timeout_s << " seconds\n"
                  << "Symbols:";
        for (const auto& symbol : config.subscription.symbols)
        {
            std::cout << ' ' << symbol;
        }
        std::cout << "\nChannels:";
        for (const auto& channel : config.subscription.channels)
        {
            std::cout << ' ' << channel;
        }
        std::cout << "\nLog: " << config.log.level << '\n'
                  << "Log file: " << config.log.file.value_or("(console)") << '\n'
                  << "Market data file: " << config.md_log.file << '\n';
    }
} // namespace md_capture

int main(int argc, char** argv)
{
    try
    {
        const auto arguments = nom::jcfg::parse_config_arguments(argc, argv, NOM_CONFIG_KEY_VALUE);
        if (arguments.help)
        {
            std::cout << "Usage: md_capture [options]\n";
            nom::jcfg::print_config_help(std::cout);
            return 0;
        }
        if (!arguments.remaining_arguments.empty())
        {
            std::cerr << "Usage: md_capture [options]\n";
            nom::jcfg::print_config_help(std::cerr);
            return 1;
        }
        if (arguments.options.check_config)
        {
            nom::jcfg::print_config_check<md_capture::app_config>(std::cout, arguments.options);
            return 0;
        }

        const auto load_config = [&]
        {
            auto loaded = nom::jcfg::load_config<md_capture::app_config>(arguments.options);
            std::cout << "Config OK (" << nom::jcfg::config_source_name(loaded.location.source) << ')';
            if (loaded.location.path)
            {
                std::cout << ": " << loaded.location.path->string();
            }
            std::cout << '\n';
            return std::move(loaded.value);
        };
        const auto config = load_config();
        // Show the settings that capture services would receive during initialization.
        std::cout << "Capture initialized\n";
        md_capture::print_capture_settings(config);
        return 0;
    }
    catch (const nom::jcfg::config_error& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
