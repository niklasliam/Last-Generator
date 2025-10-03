#ifndef KILLER_H
#define KILLER_H

#pragma once
#include "StructLibrary.h"
#include<cstdint>

class CKiller
{
public:
	struct Node { int32_t x, y; };
    Node HuntPlayer(const std::vector<std::vector<char>>& m_cRoom,
        int32_t m_iRoomX,
        int32_t m_iRoomY,
        int32_t m_iPlayerX,
        int32_t m_iPlayerY,
        const CStructLibrary& structs,
        const CStructLibrary::Killer& killer);

private:
    char m_cTile = ' ';

    const char M_C_EMPT_CMD = ' ';
    const char M_C_PLR_CMD = 'P';
    const char M_C_PLTT_CMD = 'T';
};

#endif // !KILLER_H

