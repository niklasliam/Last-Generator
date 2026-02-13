/*****************************************************************************
* Project: ConsoleProjectCpp
* File : Maps.h
* Date : 28.09.2025
* Author : Niklas Mosbach
*
* This header is responsible for making it possible for the player, to look at
* the maps before playing the game and selecting one to play. The user can inspect
* each map and decide wich to play next. This doesn't include any type of game logic,
* and is for displaying purposes only.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 28.09.2025 NM Created
******************************************************************************/

#ifndef MAPS_H
#define MAPS_H

#include"StructLibrary.h"
#include<vector>
#include <string>
#include <conio.h>
using namespace std;

#pragma once
class CMaps
{
public:
	void DisplayMapSelection(void);
	void FirstMap(void);
	void SecondMap(void);
	void ThirdMap(void);
	void FourthMap(void);
	void DisplayDefaultText(void);
	void ChooseMap(void);
	void DisplayLevel(const CStructLibrary::LevelLayout& a_level);
	void ComponentCreation(const CStructLibrary::LevelLayout& a_level);
	void Repaint(void);

private:

	/// <summary>
	/// To check if the maps display should still be running.
	/// </summary>
	bool m_bIsLooping = false;

	/// <summary>
	/// To catch the input for the map options.
	/// </summary>
	char m_cMapInput = ' ';
	/// <summary>
	/// To catch the input after the map display, what the user wants to do next.
	/// </summary>
	char m_cCheckInput = ' ';

	/// <summary>
	/// For the tiles of the level.
	/// </summary>
	char m_cTile = ' ';

	/// <summary>
	/// The player x position.
	/// </summary>
	int32_t m_iPlayerX = 0;
	/// <summary>
	/// The player y position.
	/// </summary>
	int32_t m_iPlayerY = 0;
	/// <summary>
	/// The room width.
	/// </summary>
	int32_t m_iRoomX = 0;
	/// <summary>
	/// The room height.
	/// </summary>
	int32_t m_iRoomY = 0;
	/// <summary>
	/// The game room with it's tiles.
	/// </summary>
	std::vector<std::vector<char>> m_cRoom;

	/// <summary>
	/// The text displays:
	/// </summary>
	const string M_S_SLCT_CMD = string("Select one of the following maps to view the specific layout:");
	const string M_S_FRST_CMD = string("1. Landing Site");
	const string M_S_SCND_CMD = string("2. Hollow Fields");
	const string M_S_THRD_CMD = string("3. Forgotten Path");
	const string M_S_FRTH_CMD = string("4. The Labubu Burrow");
	const string M_S_QUIT_CMD = string("Press 'q' to return to main menu");
	const string M_S_ERRR_CMD = string("\nERROR: ");
	const string M_S_NVLD_CMD = string(" is an invalid input!");
	const string M_S_CLS_CMD = string("cls");
	const string M_S_CLEAR_CMD = string("clear");
	const string M_S_PRSS_CMD = string("\nPress 'r' to return to map overview selection.");
	const string M_S_MNMN_CMD = string("Press anything else to return to main menu.");

	/// <summary>
	/// The repaint of the game symbols.
	/// </summary>
	const string M_S_SOWLL_CMD = string("\033[90m" u8"▒" "\033[0m");
	const string M_S_SDRS_CMD = string("\033[31m" u8"░" "\033[0m");
	const string M_S_SPLR_CMD = string("\033[33m" u8"⚉" "\033[0m");
	const string M_S_SVLTW_CMD = string("\033[90m" u8"𖥅" "\033[0m");
	const string M_S_SPLLT_CMD = string("\033[36m" u8"𖣟" "\033[0m");
	const string M_S_SVLT_CMD = string("\033[96m" u8"𖥝" "\033[0m");
	const string M_S_SLVR_CMD = string("\033[91m" u8"𓐟" "\033[0m");
	const string M_S_SGNS_CMD = string("\033[91m" u8"𔔝" "\033[0m");
	const string M_S_SKLLR_CMD = string("\033[91m" u8"𔘐" "\033[0m");

	/// <summary>
	/// The game symbols.
	/// </summary>
	const char M_C_RTRN_CMD = 'r';
	const char M_C_EMPT_CMD = ' ';
	const char M_C_OWLL_CMD = '#';
	const char M_C_KLLR_CMD = 'K';
	const char M_C_GNS_CMD = 'G';
	const char M_C_DRS_CMD = 'D';
	const char M_C_LVR_CMD = '*';
	const char M_C_VLTW_CMD = 'H';
	const char M_C_VLT_CMD = 'I';
	const char M_C_PLLT_CMD = 'T';
	const char M_C_PLR_CMD = 'P';

	/// <summary>
	/// Enum for the input options of the map selection menu.
	/// </summary>
	enum class E_MAP_COMMAND : char
	{
		MC_FIRST = '1',
		MC_SECOND = '2',
		MC_THIRD = '3',
		MC_FOURTH = '4',
		MC_QUIT = 'q'
	};

	/// <summary>
	/// For the value 0.
	/// </summary>
	const static int32_t M_I_VALUE_ZERO = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const static int32_t M_I_VALUE_ONE = 1;
	/// <summary>
	/// For the value 2.
	/// </summary>
	const static int32_t M_I_VALUE_TWO = 2;
	/// <summary>
	/// For the value 20.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTY = 20;
	/// <summary>
	/// For the value 25.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYFIVE = 25;
	/// <summary>
	/// For the value 27.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYSEVEN = 27;
	/// <summary>
	/// For the value 40.
	/// </summary>
	const static int32_t M_I_VALUE_FOURTY = 40;
	/// <summary>
	/// For the value 45.
	/// </summary>
	const static int32_t M_I_VALUE_FOURTYFIVE = 45;
};

#endif // !MAPS_H

