/*****************************************************************************
* Project: ConsoleProjectCpp
* File : Killer.h
* Date : 21.09.2025
* Author : Niklas Mosbach
*
* The BFS that will make the Killer know the fastest route to the player, 
* by calculating the shortest path to the desired position. The BFS algorithm
* goes through every possible move step by step and then in the end, returns 
* the most efficient one. 
* I used this website https://www.geeksforgeeks.org/dsa/breadth-first-search-or-bfs-for-a-graph/, 
* to understand the BFS and got additional help from the Perplexity AI to help me 
* impliment this part of the code. I therefore created this part of the code with
* some external code.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 21.09.2025 NM Created
******************************************************************************/

#ifndef KILLER_H
#define KILLER_H

#pragma once
#include "StructLibrary.h"
#include<cstdint>

class CKiller
{
public:
	struct Node { int32_t x, y; };
    Node HuntPlayer(const std::vector<std::vector<char>>& a_cRoom,
        int32_t a_iRoomX,
        int32_t a_iRoomY,
        int32_t a_iPlayerX,
        int32_t a_iPlayerY,
        const CStructLibrary& a_structs,
        const CStructLibrary::Killer& a_killer);

private:

    /// <summary>
    /// To let the killer know what the neighbouring space looks like.
    /// </summary>
    char m_cTile = ' ';
    /// <summary>
    /// To let the killer know what an empty space is.
    /// </summary>
    const char M_C_EMPT_CMD = ' ';
    /// <summary>
    /// To let the killer know what the player looks like.
    /// </summary>
    const char M_C_PLR_CMD = 'P';
    /// <summary>
    /// To let the killer know what a not yet thrown pallet looks like.
    /// </summary>
    const char M_C_PLTT_CMD = 'T';

    /// <summary>
    /// For the value 0.
    /// </summary>
    const static int32_t M_I_VALUE_ZERO = 0;
    /// <summary>
    /// For the value 1.
    /// </summary>
    const static int32_t M_I_VALUE_ONE = 1;
    /// <summary>
    /// For the value -1.
    /// </summary>
    const static int32_t M_I_VALUE_NEGATIVE_ONE = -1;
    /// <summary>
    /// For the value 4.
    /// </summary>
    const static int32_t M_I_VALUE_FOUR = 4;
};

#endif // !KILLER_H

