/*
* Cull Zone Limits Adjuster
* Copyright (c) 2025 Adi <adriank3d@gmail.com>
* Licensed under the MIT License (http://opensource.org/licenses/MIT)
*/
#include "LimitAdjuster.h"

#ifdef GTA3
#define PATCH_CULLZONE_DAT_SIZE 0

class CullZone : public Adjuster
{
public:
    enum
    {
        CullZones,
        AttribZones,
        ZoneIndices,
        CZBuildings, // TODO: figure out how to reuse existing ini entry
        CZTreadables, // - || -
    };

    static int numCullZones;
    static int numAttribZones;
    static int numIndices;
    static int numBuildings;
    static int numTreadables;
    static size_t CCullZone_t;
    static size_t CAttributeZone_t;
    static std::vector<char> aZones;
    static std::vector<char> aAttributeZones;
    static std::vector<unsigned short> aIndices;
    static std::vector<short> aPointersToBigBuildingsForBuildings;
    static std::vector<short> aPointersToBigBuildingsForTreadables;

    virtual const Limit* GetLimits() override;
    virtual void ChangeLimit(int id, const std::string& value) override;
    virtual void Process() override;

    static void PatchCullZones();
    static void PatchAttribZones();
    static void PatchIndices();
    static void PatchBuildingPointers();
    static void PatchTreadablePointers();
    static void ReloadCullZones();

} CullZone;
#endif
