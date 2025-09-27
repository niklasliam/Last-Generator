#ifndef KILLER_H
#define KILLER_H

#pragma once
#include "StructLibrary.h"

class CKiller
{
public:
	struct Node { int x, y; };
    Node HuntPlayer(const std::vector<std::vector<char>>& m_cRoom,
        int m_iRoomX,
        int m_iRoomY,
        int m_iPlayerX,
        int m_iPlayerY,
        const CStructLibrary& structs,
        const CStructLibrary::Killer& killer);
};

#endif // !KILLER_H

