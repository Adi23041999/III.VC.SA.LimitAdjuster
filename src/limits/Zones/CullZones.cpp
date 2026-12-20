#include "CullZones.h"
#include "plugin.h"

using namespace injector;
using namespace plugin;

#ifdef GTA3
static inline CdeclEvent <AddressListMulti<
    0x48BFD3, GAME_10EN, H_CALL,
    0x48C634, GAME_10EN, H_CALL>,
    PRIORITY_BEFORE, ArgPickNone, void()> cullZonesInitEvent;

int CullZone::numCullZones = 512;
int CullZone::numAttribZones = 288;
int CullZone::numIndices = 55000;
int CullZone::numBuildings = 5500;
int CullZone::numTreadables = 1214;
size_t CullZone::CCullZone_t = 0x34;
size_t CullZone::CAttributeZone_t = 0x1C;
std::vector<char> CullZone::aZones;
std::vector<char> CullZone::aAttributeZones;
std::vector<unsigned short> CullZone::aIndices;
std::vector<short> CullZone::aPointersToBigBuildingsForBuildings;
std::vector<short> CullZone::aPointersToBigBuildingsForTreadables;

const Adjuster::Limit* CullZone::GetLimits()
{
    static Limit limits[] =
    {
        DEFINE_LIMIT(CullZones),
        DEFINE_LIMIT(AttribZones),
        DEFINE_LIMIT(ZoneIndices),
        DEFINE_LIMIT(CZBuildings),
        DEFINE_LIMIT(CZTreadables),
        FINISH_LIMITS()
    };
    return limits;
}

void CullZone::ChangeLimit(int id, const std::string& value)
{
    switch (id)
    {
    case CullZones:
        numCullZones = std::stoi(value);
        PatchCullZones();
        break;
    case AttribZones:
        numAttribZones = std::stoi(value);
        PatchAttribZones();
        break;
    case ZoneIndices:
        numIndices = std::stoi(value);
        PatchIndices();
        break;
    case CZBuildings:
        numBuildings = std::stoi(value);
        PatchBuildingPointers();
        break;
    case CZTreadables:
        numTreadables = std::stoi(value);
        PatchTreadablePointers();
        break;
    }
}

void CullZone::Process()
{
    cullZonesInitEvent += ReloadCullZones;

    // this patches the size of the data read from cullzone.dat
    // we don't need this because we can just make the game read the cull.ipl file instead
    // and also we'd have to regenerate the .dat file to account for the new size
#if PATCH_CULLZONE_DAT_SIZE
    WriteMemory(0x524F04, numCullZones * CCullZone_t, true);
    WriteMemory(0x524F27, numAttribZones * CAttributeZone_t, true);
    WriteMemory(0x524F3A, numIndices * sizeof(unsigned short), true);
    WriteMemory(0x524F4D, numBuildings * sizeof(short), true);
    WriteMemory(0x524F60, numTreadables * sizeof(short), true);
#endif
}

void CullZone::PatchCullZones()
{
    aZones.resize(CCullZone_t * numCullZones);
    
    WriteMemory(0x524F09, &aZones[0] + 0x0, true);
    WriteMemory(0x524FFD, &aZones[0] + 0x0, true);
    WriteMemory(0x525011, &aZones[0] + 0x0, true);
    WriteMemory(0x525103, &aZones[0] + 0x0, true);
    WriteMemory(0x525117, &aZones[0] + 0x0, true);
    WriteMemory(0x525150, &aZones[0] + 0xC + 0x0, true);
    WriteMemory(0x525160, &aZones[0] + 0xC + 0x4, true);
    WriteMemory(0x52516F, &aZones[0] + 0xC + 0x8, true);
    WriteMemory(0x525181, &aZones[0] + 0x18 + 0x0, true);
    WriteMemory(0x525190, &aZones[0] + 0x18 + 0x4, true);
    WriteMemory(0x5251A2, &aZones[0] + 0x18 + 0x8, true);
    WriteMemory(0x525519, &aZones[0] + 0x0, true);
    WriteMemory(0x52553D, &aZones[0] + 0xC + 0x0, true);
    WriteMemory(0x525547, &aZones[0] + 0xC + 0x4, true);
    WriteMemory(0x525551, &aZones[0] + 0xC + 0x8, true);
    WriteMemory(0x52555B, &aZones[0] + 0x18 + 0x0, true);
    WriteMemory(0x525565, &aZones[0] + 0x18 + 0x4, true);
    WriteMemory(0x52556F, &aZones[0] + 0x18 + 0x8, true);
    WriteMemory(0x525576, &aZones[0] + 0x28, true);
    WriteMemory(0x52557F, &aZones[0] + 0x2A, true);
    WriteMemory(0x525588, &aZones[0] + 0x2C, true);
    WriteMemory(0x525590, &aZones[0] + 0x24, true);
}

void CullZone::PatchAttribZones()
{
    aAttributeZones.resize(CAttributeZone_t * numAttribZones);

    WriteMemory(0x524F2C, &aAttributeZones[0] + 0x0 + 0x0, true);
    WriteMemory(0x5251F2, &aAttributeZones[0] + 0x0 + 0x0, true);
    WriteMemory(0x5251FF, &aAttributeZones[0] + 0x0 + 0x4, true);
    WriteMemory(0x525211, &aAttributeZones[0] + 0x0 + 0x8, true);
    WriteMemory(0x525220, &aAttributeZones[0] + 0xC + 0x0, true);
    WriteMemory(0x525232, &aAttributeZones[0] + 0xC + 0x4, true);
    WriteMemory(0x525241, &aAttributeZones[0] + 0xC + 0x8, true);
    WriteMemory(0x525252, &aAttributeZones[0] + 0x18 + 0x0, true);
    WriteMemory(0x52525F, &aAttributeZones[0] + 0x1A + 0x0, true);
    WriteMemory(0x5252D3, &aAttributeZones[0] + 0x18 + 0x0, true);
    WriteMemory(0x5252E1, &aAttributeZones[0] + 0x0 + 0x0, true);
    WriteMemory(0x5252F1, &aAttributeZones[0] + 0x0 + 0x4, true);
    WriteMemory(0x525303, &aAttributeZones[0] + 0x0 + 0x8, true);
    WriteMemory(0x525312, &aAttributeZones[0] + 0xC + 0x0, true);
    WriteMemory(0x525322, &aAttributeZones[0] + 0xC + 0x4, true);
    WriteMemory(0x52532F, &aAttributeZones[0] + 0xC + 0x8, true);
    WriteMemory(0x525348, &aAttributeZones[0] + 0x0 + 0x0, true);
    WriteMemory(0x5255B4, &aAttributeZones[0] + 0x0 + 0x0, true);
    WriteMemory(0x5255BE, &aAttributeZones[0] + 0x0 + 0x4, true);
    WriteMemory(0x5255C8, &aAttributeZones[0] + 0x0 + 0x8, true);
    WriteMemory(0x5255D2, &aAttributeZones[0] + 0xC + 0x0, true);
    WriteMemory(0x5255DC, &aAttributeZones[0] + 0xC + 0x4, true);
    WriteMemory(0x5255E6, &aAttributeZones[0] + 0xC + 0x8, true);
    WriteMemory(0x5255F3, &aAttributeZones[0] + 0x18 + 0x0, true);
    WriteMemory(0x5255FA, &aAttributeZones[0] + 0x1A + 0x0, true);
}

void CullZone::PatchIndices()
{
    aIndices.resize(numIndices);
 
    WriteMemory(0x524F3F, &aIndices[0], true);
    WriteMemory(0x52562A, &aIndices[0], true);
    WriteMemory(0x52564A, &aIndices[0], true);
    WriteMemory(0x52569C, &aIndices[0], true);
    WriteMemory(0x52574B, &aIndices[0], true);
    WriteMemory(0x52582A, &aIndices[0], true);
    WriteMemory(0x52584A, &aIndices[0], true);
    WriteMemory(0x525879, &aIndices[0], true);
    WriteMemory(0x5258BC, &aIndices[0], true);
    WriteMemory(0x52596B, &aIndices[0], true);
    WriteMemory(0x525A54, &aIndices[0], true);
}

void CullZone::PatchBuildingPointers()
{
    aPointersToBigBuildingsForBuildings.resize(numBuildings);
    std::fill(aPointersToBigBuildingsForBuildings.begin(), aPointersToBigBuildingsForBuildings.end(), -1);
    
    //MakeRangedNOP(0x524C10, 0x524C50);
    //MakeRangedNOP(0x524C5A, 0x524D56);
    WriteMemory(0x524F52, &aPointersToBigBuildingsForBuildings[0], true);
    WriteMemory(0x5256ED, &aPointersToBigBuildingsForBuildings[0], true);
    WriteMemory(0x525910, &aPointersToBigBuildingsForBuildings[0], true);
}

void CullZone::PatchTreadablePointers()
{
    aPointersToBigBuildingsForTreadables.resize(numTreadables);
    std::fill(aPointersToBigBuildingsForTreadables.begin(), aPointersToBigBuildingsForTreadables.end(), -1);
    
    //MakeRangedNOP(0x524D60, 0x524DA0);
    //MakeRangedNOP(0x524DAA, 0x524EB8);
    WriteMemory(0x524F65, &aPointersToBigBuildingsForTreadables[0], true);
    WriteMemory(0x5257C8, &aPointersToBigBuildingsForTreadables[0], true);
    WriteMemory(0x5259EB, &aPointersToBigBuildingsForTreadables[0], true);
    WriteMemory(0x525AAA, &aPointersToBigBuildingsForTreadables[0], true);
}

void CullZone::ReloadCullZones()
{
    std::fill(aPointersToBigBuildingsForBuildings.begin(), aPointersToBigBuildingsForBuildings.end(), -1);
    std::fill(aPointersToBigBuildingsForTreadables.begin(), aPointersToBigBuildingsForTreadables.end(), -1);
}
#endif
