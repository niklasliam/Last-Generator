#ifndef KILLER_H
#define KILLER_H

#pragma once
#include "StructLibrary.h"

class CKiller
{
public:
	struct Node { int x, y; };
    Node HuntPlayer(const char m_cRoom[20][20],
        int m_iRoomX,
        int m_iRoomY,
        int m_iPlayerX,
        int m_iPlayerY,
        const CStructLibrary& structs);
};

#endif // !KILLER_H

