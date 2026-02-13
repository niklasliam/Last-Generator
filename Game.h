/*****************************************************************************
* Project: ConsoleProjectCpp
* File : Game.h
* Date : 18.09.2025
* Author : Niklas Mosbach
*
* This header is responsible for the logic of the game. The creation of the
* level, the display of the help, the player controller, interaction with
* all ingame features and the killer AI are managed here.This also contains 
* the game loop with it's winning/losing conditions.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 18.09.2025 NM Created
******************************************************************************/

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
	void InitializeRoom(const CStructLibrary::LevelLayout& a_level);
	void GameLoop(void);
	void CreateRoom(const CStructLibrary::LevelLayout& a_level);
	void DrawGame(void);
	void GameDetails(void);
	void PlayerInput(void);
	void PlayerInteraction(void);
	void InitiateKillerLogic(void);
	void GameWon(void);
	void GameOver(void);

private:

	/// <summary>
	/// Width of the room.
	/// </summary>
	int32_t m_iRoomX = 0;
	/// <summary>
	/// Height of the room.
	/// </summary>
	int32_t m_iRoomY = 0;
	/// <summary>
	/// Current player x position.
	/// </summary>
	int32_t m_iPlayerX = 0;
	/// <summary>
	/// Current player y position.
	/// </summary>
	int32_t m_iPlayerY = 0;

	/// <summary>
	/// To control wether the main game loop is running.
	/// </summary>
	bool m_bIsLooping = false;
	/// <summary>
	/// To catch the input for after the end screen (win/lose).
	/// </summary>
	char m_cScreenInput = ' ';
	/// <summary>
	/// To catch the input for the player
	/// </summary>
	char m_cPlayerInput = ' ';
	/// <summary>
	/// To check if the player has allready moved and used his turn.
	/// </summary>
	bool m_bPlayerMoved = false;
	/// <summary>
	/// To check if the player is right next to a gen and can therefore interact.
	/// </summary>
	bool m_bIsNextToGen = false;
	/// <summary>
	/// To count the gens that have been done.
	/// </summary>
	int32_t m_iFinishedGens = 0;
	/// <summary>
	/// To check if the player should be able to use the keypads.
	/// </summary>
	bool m_bUnlockedKeypads = false;
	/// <summary>
	/// To check if the player is right next to a keypad and can therefore interact.
	/// </summary>
	bool m_bIsNextToPad = false;
	/// <summary>
	/// To check if the player is right next to a pallet and can therefore interact.
	/// </summary>
	bool m_bIsNextToPallet = false;
	/// <summary>
	/// To ensure that the killer can't accidentally kill the player after he allready left and won.
	/// </summary>
	bool m_bIsPlayerGone = false;

	/// <summary>
	/// The game room with it's tiles.
	/// </summary>
	std::vector<std::vector<char>> m_cRoom;

	/// <summary>
	/// The struct library for all of the relevant game data.
	/// </summary>
	CStructLibrary m_structs;
	std::vector<CStructLibrary::Generator> m_generators = {};
	std::vector<CStructLibrary::Door> m_doors = {};
	std::vector<CStructLibrary::Vault> m_vaults = {};
	std::vector<CStructLibrary::Pallet> m_pallets = {};
	std::vector<CStructLibrary::Wall> m_walls = {};
	std::vector<CStructLibrary::Keypad> m_keypads = {};
	std::vector<CStructLibrary::Killer> m_killers = {};

	/// <summary>
	/// The game symbols:
	/// </summary>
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

	/// <summary>
	/// The tip displays:
	/// </summary>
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

	/// <summary>
	/// The win/lose screen displays:
	/// </summary>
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

	/// <summary>
	/// The repainted game symbols:
	/// </summary>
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

	/// <summary>
	/// Enum for the controls of the player.
	/// </summary>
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
};

#endif 

