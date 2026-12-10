#include "config.h"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>

DzzConfig g_DzzConfig;

static std::string Trim(const std::string& value)
{
    const size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
        return "";

    const size_t last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

static bool ReadBool(const std::string& value, bool fallback)
{
    if (value == "1" || value == "true")
        return true;
    if (value == "0" || value == "false")
        return false;
    return fallback;
}

void LoadDzzConfig(const char* path)
{
    std::ifstream file(path);
    if (!file.is_open())
        return;

    std::string line;
    std::string section;

    while (std::getline(file, line))
    {
        line = Trim(line);

        if (line.empty() || line[0] == ';' || line[0] == '#')
            continue;

        if (line.front() == '[' && line.back() == ']')
        {
            section = line.substr(1, line.size() - 2);
            continue;
        }

        const size_t separator = line.find('=');
        if (separator == std::string::npos)
            continue;

        const std::string key = Trim(line.substr(0, separator));
        const std::string value = Trim(line.substr(separator + 1));

        if (section == "BUTTON")
        {
            if (key == "enabled")
                g_DzzConfig.button.enabled =
                    ReadBool(value, g_DzzConfig.button.enabled);
            else if (key == "position_x")
                g_DzzConfig.button.positionX = std::strtof(value.c_str(), nullptr);
            else if (key == "position_y")
                g_DzzConfig.button.positionY = std::strtof(value.c_str(), nullptr);
            else if (key == "size")
                g_DzzConfig.button.size = std::strtof(value.c_str(), nullptr);
            else if (key == "opacity")
                g_DzzConfig.button.opacity = std::atoi(value.c_str());
        }
        else if (section == "WHEEL")
        {
            if (key == "enabled")
                g_DzzConfig.wheel.enabled =
                    ReadBool(value, g_DzzConfig.wheel.enabled);
            else if (key == "position_x")
                g_DzzConfig.wheel.positionX = std::strtof(value.c_str(), nullptr);
            else if (key == "position_y")
                g_DzzConfig.wheel.positionY = std::strtof(value.c_str(), nullptr);
            else if (key == "size")
                g_DzzConfig.wheel.size = std::strtof(value.c_str(), nullptr);
            else if (key == "opacity")
                g_DzzConfig.wheel.opacity = std::atoi(value.c_str());
            else if (key == "slots")
                g_DzzConfig.wheel.slots = std::atoi(value.c_str());
        }
    }
}
