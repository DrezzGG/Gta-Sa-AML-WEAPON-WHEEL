
#include "config.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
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

static float ReadFloat(
    const std::string& value,
    float fallback,
    float minimum,
    float maximum)
{
    char* end = nullptr;
    const float parsed = std::strtof(value.c_str(), &end);

    if (end == value.c_str() || *end != '\0' || !std::isfinite(parsed))
        return fallback;

    return std::max(minimum, std::min(parsed, maximum));
}

static int ReadInt(
    const std::string& value,
    int fallback,
    int minimum,
    int maximum)
{
    char* end = nullptr;
    const long parsed = std::strtol(value.c_str(), &end, 10);

    if (end == value.c_str() || *end != '\0')
        return fallback;

    if (parsed < minimum)
        return minimum;

    if (parsed > maximum)
        return maximum;

    return static_cast<int>(parsed);
}

void LoadDzzConfig(const char* path)
{
    if (!path)
        return;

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
            section = Trim(line.substr(1, line.size() - 2));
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
                g_DzzConfig.button.positionX =
                    ReadFloat(value, g_DzzConfig.button.positionX, 0.0f, 100.0f);

            else if (key == "position_y")
                g_DzzConfig.button.positionY =
                    ReadFloat(value, g_DzzConfig.button.positionY, 0.0f, 100.0f);

            else if (key == "size")
                g_DzzConfig.button.size =
                    ReadFloat(value, g_DzzConfig.button.size, 1.0f, 30.0f);

            else if (key == "opacity")
                g_DzzConfig.button.opacity =
                    ReadInt(value, g_DzzConfig.button.opacity, 0, 100);
        }
        else if (section == "WHEEL")
        {
            if (key == "enabled")
                g_DzzConfig.wheel.enabled =
                    ReadBool(value, g_DzzConfig.wheel.enabled);

            else if (key == "position_x")
                g_DzzConfig.wheel.positionX =
                    ReadFloat(value, g_DzzConfig.wheel.positionX, 0.0f, 100.0f);

            else if (key == "position_y")
                g_DzzConfig.wheel.positionY =
                    ReadFloat(value, g_DzzConfig.wheel.positionY, 0.0f, 100.0f);

            else if (key == "size")
                g_DzzConfig.wheel.size =
                    ReadFloat(value, g_DzzConfig.wheel.size, 10.0f, 100.0f);

            else if (key == "opacity")
                g_DzzConfig.wheel.opacity =
                    ReadInt(value, g_DzzConfig.wheel.opacity, 0, 100);

            else if (key == "slots")
                g_DzzConfig.wheel.slots =
                    ReadInt(value, g_DzzConfig.wheel.slots, 10, 10);
        }
    }
}
