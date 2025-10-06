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
	void DisplayLevel(const CStructLibrary::LevelLayout& level);
	void ComponentCreation(const CStructLibrary::LevelLayout& level);
	void Repaint(void);

private:
	bool m_bIsLooping = false;
	char m_cMapInput = ' ';
	char m_cCheckInput = ' ';
	char m_cTile = ' ';
	int32_t m_iPlayerX = 0;
	int32_t m_iPlayerY = 0;
	int32_t m_iRoomX = 0;
	int32_t m_iRoomY = 0;
	std::vector<std::vector<char>> m_Room;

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
	const string M_S_SOWLL_CMD = string("\033[90m" u8"▒" "\033[0m");
	const string M_S_SDRS_CMD = string("\033[31m" u8"░" "\033[0m");
	const string M_S_SPLR_CMD = string("\033[33m" u8"⚉" "\033[0m");
	const string M_S_SVLTW_CMD = string("\033[90m" u8"𖥅" "\033[0m");
	const string M_S_SPLLT_CMD = string("\033[36m" u8"𖣟" "\033[0m");
	const string M_S_SVLT_CMD = string("\033[96m" u8"𖥝" "\033[0m");
	const string M_S_SLVR_CMD = string("\033[91m" u8"𓐟" "\033[0m");
	const string M_S_SGNS_CMD = string("\033[91m" u8"𔔝" "\033[0m");
	const string M_S_SKLLR_CMD = string("\033[91m" u8"𔘐" "\033[0m");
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
};

#endif // !MAPS_H

