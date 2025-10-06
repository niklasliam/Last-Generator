#ifndef GAME_H
#define GAME_H

#pragma once
#include <string>
#include <vector>
#include <conio.h>
#include <cstdint>
#include "StructLibrary.h"
using namespace std;

class CGame
{
public:
	void InitializeRoom(const CStructLibrary::LevelLayout& level);
	void GameLoop(void);
	void CreateRoom(const CStructLibrary::LevelLayout& level);
	void DrawGame(void);
	void GameDetails(void);
	void PlayerInput(void);
	void PlayerInteraction(void);
	void InitiateKillerLogic(void);
	void GameWon(void);
	void GameOver(void);

private:
	int32_t m_iRoomX = 0;
	int32_t m_iRoomY = 0;
	int32_t m_iPlayerX = 0;
	int32_t m_iPlayerY = 0;

	bool m_bIsLooping = false;
	char m_cScreenInput = ' ';
	char m_cPlayerInput = ' ';
	bool m_bPlayerMoved = false;
	bool m_bIsNextToGen = false;
	int32_t m_iFinishedGens = 0;
	bool m_bUnlockedKeypads = false;
	bool m_bIsNextToPad = false;
	bool m_bIsNextToPallet = false;
	bool m_bIsPlayerGone = false;
	std::vector<std::vector<char>> m_Room;

	CStructLibrary m_structs;
	std::vector<CStructLibrary::Generator> m_generators = {};
	std::vector<CStructLibrary::Door> m_doors = {};
	std::vector<CStructLibrary::Vault> m_vaults = {};
	std::vector<CStructLibrary::Pallet> m_pallets = {};
	std::vector<CStructLibrary::Wall> m_walls = {};
	std::vector<CStructLibrary::Keypad> m_keypads = {};
	std::vector<CStructLibrary::Killer> m_killers = {};

	const char M_C_WLL_CMD = '#';
	const char M_C_EMPT_CMD = ' ';
	const char M_C_VLTW_CMD = 'H';
	const char M_C_VLT_CMD = 'I';
	const char M_C_PLTT_CMD = 'T';
	const char M_C_GENS_CMD = 'G';
	const char M_C_DRS_CMD = 'D';
	const char M_C_LVR_CMD = '*';
	const char M_C_KLLR_CMD = 'K';
	const char M_C_DRSD_CMD = 'E';
	const char M_C_GNSD_CMD = 'C';
	const char M_C_LVRD_CMD = 'Q';
	const char M_C_LNBR_CMD = '\n';
	const string M_S_PLR_CMD = string("Player: ");
	const string M_S_VLTS_CMD = string("Vaults: ");
	const string M_S_PLTT_CMD = string("Pallets: ");
	const string M_S_KLLR_CMD = string("Killer: ");
	const string M_S_LVR_CMD = string("Lever: ");
	const string M_S_DRS_CMD = string("Door: ");
	const string M_S_XGNS_CMD = string("x Gens: ");
	const string M_S_BCKS_CMD = string("/");
	const string M_S_FNGN_CMD = string("x finished Gens: ");
	const string M_S_CLS_CMD = string("cls");
	const string M_S_CLEAR_CMD = string("clear");
	const string M_S_QUIT_CMD = string("Press 'q' to quit at any time.");
	const string M_S_WON_CMD = u8R"(:X$&$&&$$$&&$$$$&&$$$&&$$$&&$$$$&&$$$&&$$$&&$$$$&&$$$&&$$$&&$$$$&&$$$&&$$$&&$$$$&&$$$&&$$$&&$$$&&$$$$&&$&$$$:
$&$$$$$&&$$$&&$$$$&&$$$&&$$$&&$$$$&&$$$&&$$$&&$&$X$$$XXX$$XXX$$$XX$$$$$&&$$$&&$$$$&&$$$&&$$$&&$$$&&$$$$$&$&$$
$$&$&$$$$&$$$$&&$$$$&$$$$&$$$$&&$$$$&$$$$&$$$$$&...................$&$$$$&$$$$&&$$$$&$$$$&$$$$&$$$$&&$$&$$&$$
$$&$$&&$$&$&$$$$&&$$&$&$$&$&$$$$&&$$&$&$$&$&$$&&:..........;$$+....$$&&$$&$&$$$$&&$$&$&$$&$&$$&$&$$$$&$$$&$$&
$$$&$$$&$$$&$&$$$$&$$$&$$$$&$&$$$$&$$$&$$$$&$$$&.........:.$$&$;...$$$$&$$$&$&$$$$&$$$&$$$$&$$$$&$&$$&$$&$$&$
$&$$&$$&$$&$$&$&$$&$$&$$&$$$$&$&$$&$$&$$&$$$&&$&.........:x;$&x:...$&$$&$$&$$&$&$$&$$&&$++;;;+++$&$$&$$&$$&$$
$$&$$&$$&$$$&$$&$$$&$$$&$$&$$$$&$$$&$$$&$$&$$$$&:....x$&&$$&$$.....$$&$$&$$$&$$&$$$&$$$$&;.......:$&$$&$$&$$&
$$&$&$XX$$$XX$$$&$$&$$&$$&$&&$XX$&$$&$$&$$&$$&$&..:&&$&$$&$$$&x....$$&$$&$$&$$&$$&$$&$$&$&$;.......x$&$$&$$&$
$$$$$x.........:&$$$&$$$&$$$&+..$&&x:.$$&$$&$$$&..$&+..$&$&$&$&$$$$$$$&$$&$$$&$$&$$$&$$&$&$&$:......:x&&$$&$$
$&$&$X..x&$$&$$&$$$$$&$&$$$$&$$$$$$...$$&$$&$$&&:X$;.:$$&$$:.;XXXXX$&$$&$$&+;;;;;;;;;;;;;;;;;;:.......:$&&$$&
$$$&$x..+XXXXXX$$&x..;&+..x&&+..$$.....+&$$$&$$&....:&&$$$.........$$&$$&$&:............................:$&$$
$$&$$x.........X&&$$....:$$&$+..$&$...$$&$&$$&$&....$&$$&$x........$$&$$&$$:............................:$$&$
$$&$&X..x&&&&&&&$$$&$...X&$&&;..$$$..:$$$$&$$&$&:..;$$&:$$&+.......$$$&$$&&;;:::;;:::;;;:::;;:........:X&$$&$
$$$$$x..x&&&&&&$&&$$..:..x&$&+..$$&...&&$$$&$::::::$&$..:$&$.:.....$&$$&$$$$$$$$$$$$$$$$$$$&$:......:+$&$$&$$
$&$&$x..........$&+..x$x..;$&+..$&&;...;&&$&;$&$&&$&$....:$&$......$$&$$&$$&$$&$$&&$$&$$&&$;.......;$&$$$&$$&
$$$&&&&&&&&&&&&&$$&&&$$&&&&&$&&&&$$$&$$&$$$$$&$$:.........;$$$.....$$&$$&$$&$$&$$$$&$$&&$x.......:$&$$&$$&$$&
$$&$$$$&$$&$$&$$&&$$$&$$&$$&$&&$&$$$&&$&$$&$&&$&...........;&&X....$$$&$$&$$&$$&&$$&$$$$::::::::$&$&$$&$$$&$$
$$&$$&$$$$$$$$$$$$$&$$&$$$$$$$$$$&&$$$$$&$$$$$$&............;$&:...$&$$&$$&$$&$$$&$$&&$&&$$&$$&&&&$$&$$&&$$&$
$$$&$$&$&&$&&$&&$$&$$$&$$&&$&$$&$$$&$$&$$&$&$&&+............;x....;&$$$&$$&$$&$$$&$$$$$$$$&$$$$$$$&$$&$$$&$$&
$$$&$$&$$$$$$$$$&$$$&$$&$$$$&$$&$$$&$$&$$&$$&$+;;;;;;;;;;;;$&$+;;X&&$&$$&$$&$$&&$$&&$$&$$&$$&&$$&$$&$$&$$&$$&
$&$$&$$&$$&$$&$$&$$&$$$&$$&$$&$$&&$$&$$&$$&$$$$&&$$&&$$&$$&$$$&$&$$$$&$$&$$&$$$$&$$$&$$&$$$&$$&$$&$$&$$&$$&$$
:$$&&$$&$$&$$&$$$&$$$&$$&$$&$$&$$$&$$&$$&$$&$&$$$&$$$&$$&$$&$$$$&$$&$$&$$&$$&&$$&$$$&$$&$$&$$$&$$&$$&$$&$&$$:)";
	const string M_S_OVER_CMD = u8R"(
					      ⣛⣤⣿⣦⣰⠀⠀⠀⠀⠀⠀ ⠀   ⠀⠀⠀⠀ ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀  ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣨⣿⣿⠿⠻⣿⡙⠆⠀⠀⣠⣾⡟⢹⣶⣦⡄⠀⠀⠀⠀⠀ ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀ ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⣿⣿⠋⠀⢠⣿⣧⡞⠀⣴⣿⣿⣿⡟⠉⢿⣷⡄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀ ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣿⣿⡟⠀⣤⠉⣿⣿⠀⢠⣿⣿⣿⡟⠀⠀⢸⣿⣟⠂⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣺⣿⣿⠀⣰⣿⠀⣿⣿⠀⣾⣿⣿⡟⠀⣠⡄⢸⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣿⣿⠃⠀⣿⡏⢠⣿⣿⣤⣿⣿⣿⠁⢸⣿⡇⢸⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢸⣿⣿⣀⣼⣿⣷⣿⡿⣿⠿⠿⣿⣧⣠⣿⣿⢁⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣞⣹⡿⣿⣿⣿⣿⣻⣿⣷⣧⣰⡀⠉⠀⢀⡠⠎⠩⣭⣿⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀  ⣰⠟⣻⣿⡿⢿⣿⣿⣿⣿⣷⣿⣿⣿⡇⠀⡙⣻⣦⠀⢸⣖⠒⠺⣷⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀  ⢸⣷⡿⠋⣹⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣧⣾⣿⡿⣿⣷⣏⠉⢛⣀⣼⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⣶⡟⢉⣴⣿⣿⣿⣿⣿⣿⣿⡿⠛⠛⠋⠉⠛⠻⢿⣿⣿⣽⣿⣿⣿⣿⣿⣿⣷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⡿⢟⣿⣿⣿⣿⣿⣿⣿⡿⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠉⠉⠙⠻⣿⣿⣽⣿⣷⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡼⣷⣿⡟⣿⣿⣿⣿⣿⡟⠀⠀⠀⣀⠖⠰⢦⠤⠤⠀⠀⠀⠀⠀⠀⠀⢀⡸⣿⣿⣻⣿⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢱⣿⣿⣿⣿⣿⣿⣿⣟⠀⠀⠀⢠⠏⠀⣾⡿⣷⡀⠀⠀⠀⠀⡾⠋⣩⡍⠁⢸⣿⣿⣻⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡿⣿⣿⣿⣿⣿⣿⣿⣿⠰⡀⠀⢸⠀⢸⣿⣿⣿⠃⠀⠀⠀⢸⠃⢰⣿⣿⠀⢸⣿⣿⣿⣿ ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⣿⣿⣿⣿⣿⣿⣿⣿⡇⠻⣄⠈⢧⠈⠿⠿⠋⠀⢠⣶⣤⣬⠀⢸⣿⡏⠀⢸⣿⣿⣿⠃⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣿⣿⣿⣿⣿⣿⣿⣦⡈⠳⣄⡀⠀⠀⠀⠀⠀⠙⠉⠀⠁⠘⠛⢁⣰⣿⣿⣿⣿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢿⣿⣿⣿⣿⣿⣿⣿⣿⣶⣄⣉⡳⠶⠤⣤⣀⣀⣀⣀⣀⣤⣶⣿⣿⣿⣿⠏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   ⠀⠀⠀⠀⠉⠻⣿⣿⣿⣿⣍⣿⣿⣿⣿⣿⣿⣶⣶⣶⣿⣿⣿⣷⣾⣿⣿⣿⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀    ⠀⠀⠀⠀⠸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣦⣤⣄⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀  ⠀⠀⠀⠀⢰⣤⣽⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⢧⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀   ⠀⠀⠀⠀⠀⠀⠀⢰⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⢿⣿⣿⣿⣿⣿⣿⣿⣿⡗⢤⣤⠾⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ ⠀⠀⠀⠀⠀⠀⠀⢀⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣷⣽⣿⣿⣿⣿⣿⣿⣿⣿⠟⠁⠀⠀⠀⠀⠀⠀⠀⠀  ⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠛⠻⠟⠋⠁⠀⠀⠀⠀⠀⠀⠀    ⠀⠀⠀⠀
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀    ⠀⠀    
		⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ ⠀⠀⠀⠀⠀⠀⢀⣴⣟⠁⢸⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⠀⠀⠀⠀⠀⠀⠀⠀     ⠀⠀    
		⠀⠀⠀⠀⠀⠀⠀⠀             ⢼⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠃⠀⠀⠀⠀⠀⠀             
		⠀⠀⠀⠀⠀⠀⠀⠀⠀    ⠀⠀   ⠀⠀⠀⠀ ⢹⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⡇⠀⠀⠀⠀               ⠀⠀                  ⠀⠀                
		⠀⠀    ⠀⠀⠀⠀⠀            ⣾⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣟⣭⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣄)";

	const string M_S_SPLR_CMD = string("\033[33m" u8"⚉" "\033[0m");
	const string M_S_SKLLR_CMD = string("\033[91m" u8"𔘐" "\033[0m");
	const string M_S_SWLL_CMD = string("\033[90m" u8"▒" "\033[0m");
	const string M_S_SDRS_CMD = string("\033[31m" u8"░" "\033[0m");
	const string M_S_SDRSD_CMD = string("\033[32m" u8"░" "\033[0m");
	const string M_S_SGNS_CMD = string("\033[91m" u8"𔔝" "\033[0m");
	const string M_S_SGNSD_CMD = string("\033[92m" u8"𔔝" "\033[0m");
	const string M_S_SLVR_CMD = string("\033[91m" u8"𓐟" "\033[0m");
	const string M_S_SLVRD_CMD = string("\033[32m" u8"𓐟" "\033[0m");
	const string M_S_SVLTW_CMD = string("\033[90m" u8"𖥅" "\033[0m");
	const string M_S_SVLT_CMD = string("\033[36m" u8"𖣟" "\033[0m");
	const string M_S_SPLTT_CMD = string("\033[96m" u8"𖥝" "\033[0m");
	const string M_S_SPLRS_CMD = string("\033[33m" u8"⚉  " "\033[0m");
	const string M_S_SVLTSS_CMD = string("\033[36m" u8"𖣟  " "\033[0m" "\033[0m");
	const string M_S_SPLTSS_CMD = string("\033[96m" u8"𖥝" "\033[0m");
	const string M_S_SKLLRS_CMD = string("\033[91m" u8"𔘐  " "\033[0m");
	const string M_S_SLVRS_CMD = string("\033[91m" u8"𓐟  " "\033[0m");
	const string M_S_SDRSS_CMD = string("\033[31m" u8"░" "\033[0m");
	const string M_S_SXGNSS_CMD = string("\033[91m" u8"𔔝  " "\033[0m");
	const string M_S_SBCKSS_CMD = string("\033[92m" u8"𔔝 " "\033[0m");

	//Enum for the controls of the player 
	enum class E_GAME_COMMAND : char
	{
		GC_None = 0,
		GC_Up = 'w',
		GC_Down = 's',
		GC_Left = 'a',
		GC_Right = 'd',
		GC_Quit = 'q',
		GC_Interact = ' ',
		GC_Count
	};
};

#endif 

