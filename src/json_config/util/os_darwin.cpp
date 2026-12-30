// SPDX-FileCopyrightText: 2026 Alexey Tkachenko
// SPDX-License-Identifier: MIT

#include "os.h"

#include <mach-o/dyld.h>

import std;

namespace nom::jcfg::os
{
    std::filesystem::path executable_path()
    {
        std::uint32_t size{};
        _NSGetExecutablePath(nullptr, &size);
        std::vector<char> path(size);
        if (size == 0 || _NSGetExecutablePath(path.data(), &size) != 0)
        {
            throw std::runtime_error("_NSGetExecutablePath failed");
        }
        return std::filesystem::canonical(path.data());
    }
} // namespace nom::jcfg::os
