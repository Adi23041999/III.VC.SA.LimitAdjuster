/*
* Car Generators Limit Adjuster
* Copyright (c) 2025 Adi <adriank3d@gmail.com>
* Licensed under the MIT License (http://opensource.org/licenses/MIT)
*/

#pragma once
#include "LimitAdjuster.h"
#include "OLACommon.h"

#ifdef GTA3
class CarGenerators : public SimpleAdjuster
{
public:
    static std::vector<class CCarGenerator> CarGeneratorArray;

    virtual const char* GetLimitName() override;
    virtual void ChangeLimit(int id, const std::string& value) override;

    static void CopyCarGen(CCarGenerator& lhs, const CCarGenerator& rhs);
    
    static void SaveAllCarGenerators(uint8* buffer, uint32* size);
    static void LoadAllCarGenerators(uint8* buffer, uint32 size);
} CarGenerators;
#endif // GTA3
