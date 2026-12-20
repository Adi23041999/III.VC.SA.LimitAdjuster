#ifdef GTA3
#include "PedGroups.h"
#include "CPopulation.h"
#include "CTheZones.h"
#include "CStreaming.h"
#include "CGeneral.h"
#include "CFileMgr.h"

using namespace injector;

int8 PedGroup::NumPedGroups = 31;
int8 PedGroup::NumPedGroupModels = 8;
int32 PedGroup::ms_pPedGroups[PedGroup::MaxEntries][PedGroup::MaxEntries];

const Adjuster::Limit* PedGroup::GetLimits()
{
    static Limit limits[] =
    {
        DEFINE_LIMIT(PedGroups),
        DEFINE_LIMIT(PedGroupModels),
        FINISH_LIMITS()
    };
    return limits;
}

void PedGroup::ChangeLimit(int id, const std::string& value)
{
    switch (id)
    {
    case PedGroups:
		NumPedGroups = std::min(127, std::stoi(value));
        break;
	case PedGroupModels:
		NumPedGroupModels = std::min(127, std::stoi(value));
		break;
    }
}

static int32 max = PedGroup::MaxEntries;
void PatchArrayAccess(uintptr_t adr)
{
	WriteMemory<uint8>(adr + 0, 0x0F, true);
	WriteMemory<uint8>(adr + 1, 0xAF, true);
	WriteMemory<uint8>(adr + 2, 0x05, true);
	WriteMemory<int32*>(adr + 3, &max, true);
}

void PedGroup::Process()
{
    if (NumPedGroups > 31 || NumPedGroupModels > 8)
    {
		for (int32 i = 0; i < MaxEntries; ++i)
			for (int32 j = 0; j < MaxEntries; ++j)
				ms_pPedGroups[i][j] = -1;


		WriteMemory(0x40AA71, ms_pPedGroups, true);
		WriteMemory(0x40AAB1, ms_pPedGroups, true);
		WriteMemory(0x40AD21, ms_pPedGroups, true);
		WriteMemory(0x4F38C6, ms_pPedGroups, true);
		WriteMemory(0x4F5772, ms_pPedGroups, true);

		PatchArrayAccess(0x40AA65);
		WriteMemory<int8>(0x40AA89 + 2, NumPedGroupModels, true);

		PatchArrayAccess(0x40AAA5);
		WriteMemory<int8>(0x40AAC4 + 2, NumPedGroupModels, true);

		PatchArrayAccess(0x40AD15);
		WriteMemory<int8>(0x40AD37 + 2, NumPedGroupModels, true);

        MakeJMP(0x4F3870, LoadPedGroups);
        MakeJMP(0x4F5720, ChooseCivilianOccupation);
    }
}

int PedGroup::ChooseCivilianOccupation(int group)
{
    return ms_pPedGroups[group][CGeneral::GetRandomNumberInRange(0, NumPedGroupModels)];
}

void PedGroup::LoadPedGroups()
{
	int fd;
	char line[1024];
	int nextPedGroup = 0;
	// char unused[16]; // non-existence of that in mobile kinda verifies that
	char modelName[256];

	CFileMgr::ChangeDir("\\");
	fd = CFileMgr::OpenFile("DATA\\PEDGRP.DAT", "r");
	while (CFileMgr::ReadLine(fd, line, sizeof(line))) {
		int end;
		// find end of line
		for (end = 0; ; end++) {
			if (line[end] == '\n')
				break;
			if (line[end] == ',' || line[end] == '\r')
				line[end] = ' ';
		}
		line[end] = '\0';
		int cursor = 0;
		int i;
		for (i = 0; i < NumPedGroupModels; i++) {
			while (line[cursor] <= ' ' && line[cursor] != '\0')
				++cursor;

			if (line[cursor] == '#')
				break;

			// find next whitespace
			int nextWhitespace;
			for (nextWhitespace = cursor; line[nextWhitespace] > ' '; ++nextWhitespace)
				;

			if (cursor == nextWhitespace)
				break;

			// read until next whitespace
			strncpy(modelName, &line[cursor], nextWhitespace - cursor);
			modelName[nextWhitespace - cursor] = '\0';
			CModelInfo::GetModelInfo(modelName, &ms_pPedGroups[nextPedGroup][i]);
			cursor = nextWhitespace;
		}
		if (i == NumPedGroupModels)
			nextPedGroup++;
	}
	CFileMgr::CloseFile(fd);
}
#endif // GTA3
