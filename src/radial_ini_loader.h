#pragma once

#include <fstream>
#include <string>

#include "radial_ini_parser.h"

inline bool LoadWeaponNames(
    const char* path,
    WeaponNameList& output)
{
    if (!path)
        return false;

    std::ifstream file(path);

    if (!file.is_open())
        return false;

    output.Clear();

    std::string line;
    int loaded = 0;

    while (std::getline(file, line))
    {
        line = TrimWeaponText(line);

        if (line.empty() || line[0] == ';' || line[0] == '#')
            continue;

        if (ParseWeaponNameLine(line, output))
            ++loaded;
    }

    return loaded > 0;
}
