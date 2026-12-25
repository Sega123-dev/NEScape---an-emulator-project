#include "reader.hpp"
#include "../NROM/nrom.hpp"
#include "../CNROM/cnrom.hpp"
#include "../UxROM/uxrom.hpp"
#include "../MMC1/mmc1.hpp"
#include "../MMC3/mmc3.hpp"
#include "../AxROM/axrom.hpp"
#include "../Color_Dreams/color_dreams.hpp"

#include "../../../devkit/utils.hpp"

#include "../../bus/bus.hpp"
#include "../../ppu/ricoh2c02ntsc.hpp"
#include <iostream>
#include <cstdint>
#include <fstream>
#include <vector>

uint8_t header[16];
int prgRomSize;
int chrRomSize;
uint8_t flag6;
uint8_t flag7;
int mapperID;
bool verticalMirroring;
bool SRAM;
bool fourScreenMirroring;
std::vector<uint8_t> PRG_ROM;
std::vector<uint8_t> CHR_ROM;

void reset()
{
    memset(header, 0, 16);
    prgRomSize = 0;
    chrRomSize = 0;
    flag6 = 0;
    flag7 = 0;
    mapperID = 0;
    verticalMirroring = false;
    SRAM = false;
    fourScreenMirroring = false;

    PRG_ROM.clear();
    CHR_ROM.clear();
}

Mapper *dumpROM(const char *filename)
{
    reset();
    std::vector<char> headerBuffer;
    std::vector<char> prgBuffer;
    std::vector<char> chrBuffer;
    std::ifstream rom(filename, std::ios::binary);

    if (rom.fail())
    {
        logs.sendMsg("Failed to open ROM!", ERROR);
        return nullptr;
    }

    headerBuffer.resize(16);

    if (!rom.read(headerBuffer.data(), 16))
    {
        logs.sendMsg("Failed to open Header!", ERROR);
        return nullptr;
    }

    for (int i = 0; i < 16; i++)
    {
        header[i] = static_cast<uint8_t>(headerBuffer[i]);
        std::cout << (int)header[i] << " ";
    }
    std::cout << std::endl;
    logs.sendMsg("Header parsed!", INFO);

    if (!(header[0] == 0x4E && header[1] == 0x45 && header[2] == 0x53 && header[3] == 0x1A))
    {
        logs.sendMsg("Invalid NES ROM!", ERROR);
        return nullptr;
    }

    flag6 = header[6];
    flag7 = header[7];

    prgRomSize = header[4] * 0x4000;
    chrRomSize = header[5] * 0x2000;

    verticalMirroring = (flag6 & 1);
    SRAM = (flag6 & 2);
    fourScreenMirroring = (flag6 & 8);

    mapperID = (flag6 >> 4) | (flag7 & 0xF0);

    bool trainer = (flag6 & 4) != 0;
    if (trainer)
        rom.seekg(512, std::ios::cur);

    std::cout << "Trainer present: " << trainer << "\n";
    prgBuffer.resize(prgRomSize);
    chrBuffer.resize(chrRomSize);

    if (!rom.read(prgBuffer.data(), prgRomSize))
    {
        logs.sendMsg("Failed PRG read!", ERROR);
        return nullptr;
    }
    if (!rom.read(chrBuffer.data(), chrRomSize))
    {
        logs.sendMsg("Failed CHR read!", ERROR);
        return nullptr;
    }
    rom.read(prgBuffer.data(), prgRomSize);
    PRG_ROM.assign(prgBuffer.begin(), prgBuffer.end());

    if (chrRomSize == 0)
    {
        CHR_ROM.resize(0x2000, 0);
        logs.sendMsg("CHR RAM allocated.", INFO);
    }
    else
    {
        rom.read(chrBuffer.data(), chrRomSize);
        CHR_ROM.assign(chrBuffer.begin(), chrBuffer.end());
        logs.sendMsg("CHR parsed.", INFO);
    }

    rom.close();

    std::cout << "Reader PRG size: " << PRG_ROM.size() << "\n";
    std::cout << std::hex;

    std::cout << "Reader CHR size: " << CHR_ROM.size() << "\n";
    std::cout << std::hex;

    for (int i = 0; i < 16; i++)
    {
        std::cout << (int)PRG_ROM[PRG_ROM.size() - 16 + i] << " ";
    }

    Mapper *mapper = chooseMapper();
    if (!mapper)
    {
        logs.sendMsg("Mapper creation failed!", FATAL);
        return nullptr;
    }
    std::cout << "PRG blocks: " << (int)header[4] << "\n";
    std::cout << "CHR blocks: " << (int)header[5] << "\n";
    std::cout << "Mapper: " << (int)mapperID << "\n";

    return mapper;
}

Mapper *chooseMapper()
{
    switch (mapperID)
    {
    case 0:
        logs.sendMsg("NROM chosen.", INFO);
        return new NROM(PRG_ROM, CHR_ROM, verticalMirroring);

    case 1:
        logs.sendMsg("MMC1 chosen.", INFO);
        return new MMC1(PRG_ROM, CHR_ROM, fourScreenMirroring, verticalMirroring);
    case 2:
        logs.sendMsg("UXROM chosen.", INFO);
        return new UXROM(PRG_ROM, CHR_ROM, verticalMirroring);
    case 3:
        logs.sendMsg("CNROM chosen.", INFO);
        return new CNROM(PRG_ROM, CHR_ROM);

    case 4:
        logs.sendMsg("MMC3 chosen.", INFO);
        return new MMC3(PRG_ROM, CHR_ROM, verticalMirroring);

    case 7:
        logs.sendMsg("AXROM chosen.", INFO);
        return new AXROM(PRG_ROM, CHR_ROM);
    case 11:
        logs.sendMsg("Color Dreams chosen.", INFO);
        return new Color_Dreams(PRG_ROM, CHR_ROM);
    default:
        std::cerr << "NEScape does not support mapper " << mapperID << '\n';
        return nullptr;
    }
};
