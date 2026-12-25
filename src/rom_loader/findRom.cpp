#include "findRom.hpp"
#include <iostream>
#include "../../devkit/utils.hpp"

namespace fs = std::filesystem;

fs::path findRom()
{
    fs::path cartridge = "cartridge";

    if (!fs::exists(cartridge))
        logs.sendMsg("No file detected!", ERROR);

    if (!fs::is_directory(cartridge))
        logs.sendMsg("No working dir!", FATAL);

    fs::path romPath;
    int romCount = 0;

    for (const auto &entry : fs::directory_iterator(cartridge))
    {
        if (entry.is_regular_file() &&
            entry.path().extension() == ".nes")
        {
            romPath = entry.path();
            romCount++;
        }
    }

    if (romCount == 0)
    {
        romName = "Cartridge Empty";
        return "default/Cartridge_Empty.nes";
    }

    if (romCount > 1)
    {
        logs.sendMsg("Only one ROM in the cartridge folder is allowed!", ERROR);
        return {};
    }
    romName = romPath.stem().string();
    return romPath;
}
