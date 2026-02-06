/*****************************************************************************
* Project: ConsoleProjectCpp
* File : Engine.h
* Date : 18.09.2025 
* Author : Niklas Mosbach
*
* This header is the main controller of the application. The program start,
* main menu, input catching and the switch between all menu features is 
* managed from here. The lifecycle is also contolled here.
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

#ifndef ENGINE_H
#define ENGINE_H

#pragma once
#include <string>
#include <conio.h>
using namespace std;

class CEngine
{
public:
	void Initialize(void);
	void Run(void);
	void StartGame(void);
	void DisplayInstructions(void);
	void DisplayMaps(void);
	void DisplayCredits(void);
	bool GetRun(void);
	void Finalize(void);

private:

	/// <summary>
	/// To ensure if the main loop is running.
	/// </summary>
	bool m_bIsRunning = false;

	/// <summary>
	/// The input to navigate the main menu.
	/// </summary>
	char m_cMenuInput = ' ';
	/// <summary>
	/// The input to navigate the instructions menu.
	/// </summary>
	char m_cInstInput = ' ';

	/// <summary>
	/// The text displays:
	/// </summary>
	const string M_S_START_CMD = string("1. Start Game");
	const string M_S_INST_CMD = string("2. Game Instructions");
	const string M_S_MAP_CMD = string("3. Map Overview");
	const string M_S_CRED_CMD = string("4. Credits");
	const string M_S_EXIT_CMD = string("5. Exit");
	const string M_S_FIN_CMD = string("Application ended...");
	const string M_S_CLS_CMD = string("cls");
	const string M_S_CLEAR_CMD = string("clear");
	const string M_S_RULE_CMD = string("The Instructions of the Game:");
	const string M_S_ERR_CMD = string("ERROR: ");
	const string M_S_NOCO_CMD = string(" was no correct command.");
	const string M_S_CRHE_CMD = string("Credits:");
	const string M_S_DVLP_CMD = string("\n\n" "Developer- Niklas Mosbach");
	const string M_S_LART_CMD = string("\n\n" "Labubu ASCII-Art- anonymous submitter");
	const string M_S_PRSS_CMD = string("\n\n\n" "Press any key to return to main menu");
	const string M_S_TXT1_CMD = string("\n\n" "Welcome to the Labubu Escape!");
	const string M_S_TXT2_CMD = string("\n" "You will take control of the Player ");
	const string M_S_TXT3_CMD = string("using the W,A,S,D, keys to move around and the Spacebar to interact.");
	const string M_S_TXT4_CMD = string("\n" "Your goal is to escape. You will achieve that by repairing all of the Generators ");
	const string M_S_TXT5_CMD = string("\n" "that are scattered across the map. Each Generator is repaired by standing right next");
	const string M_S_TXT6_CMD = string("\n" "to them, while pressing the interaction key. ");
	const string M_S_TXT7_CMD = string("Be carefull though, as interacting will count as moving!");
	const string M_S_TXT8_CMD = string("\n" "Once all Generators have been repaired you will have to pull a Lever ");
	const string M_S_TXT9_CMD = string("\n" "three times to open the associated Door ");
	const string M_S_TXT10_CMD = string("and leave.");
	const string M_S_TXT11_CMD = string("\n" "There is a danger though, as you will try to get done with all of these tasks, ");
	const string M_S_TXT12_CMD = string("\n" "you will be constantly hunted by an evil Labubu, ");
	const string M_S_TXT13_CMD = string("\n" "If the Labubu catches you in any way, you will immediately go game over.");
	const string M_S_TXT14_CMD = string("\n" "To prevent this from happening you have a way of building up distance.");
	const string M_S_TXT15_CMD = string("\n" "Across the whole map there will be vaults ");
	const string M_S_TXT16_CMD = string("that you can use to jump across a wall.");
	const string M_S_TXT17_CMD = string("\n" "The Labubu will not be able to do the same and as a result, will have to walk around.");
	const string M_S_TXT18_CMD = string("\n" "But that's not all, there will also be Pallets ");
	const string M_S_TXT19_CMD = string("You and the Labubu will be able to go through those kind of tiles");
	const string M_S_TXT20_CMD = string("\n" "Standing right next to a Pallet and using the interaction key, ");
	const string M_S_TXT21_CMD = string("will cause it to fall down.");
	const string M_S_TXT22_CMD = string("\n" "From this point on, it can be used as a vault.");
	const string M_S_TXT23_CMD = string("\n\n" "Hint: Using the interaction key without an interactable on purpose, ");
	const string M_S_TXT24_CMD = string("might prove helpfull at times.");
	const string M_S_SPLR_CMD = string("\033[33m" u8"⚉" "\033[0m" " , ");
	const string M_S_SGNS_CMD = string("\033[91m" u8"𔔝 " "\033[0m");
	const string M_S_SLVR_CMD = string("\033[91m" u8"𓐟" "\033[0m" " , ");
	const string M_S_DRS_CMD = string("\033[31m" u8"░" "\033[0m" " , ");
	const string M_S_SKLLR_CMD = string("\033[91m" u8"𔘐" "\033[0m" " . ");
	const string M_S_SVLT_CMD = string("\033[36m" u8"𖣟" "\033[0m" " , ");
	const string M_S_SPLT_CMD = string("\033[96m" u8"𖥝" "\033[0m" " . ");
	const string M_S_INI_CMD = u8R"(  ________            __          __          __             ______                         
 /_  __/ /_  ___     / /   ____ _/ /_  __  __/ /_  __  __   / ____/_____________ _____  ___ 
  / / / __ \/ _ \   / /   / __ `/ __ \/ / / / __ \/ / / /  / __/ / ___/ ___/ __ `/ __ \/ _ \
 / / / / / /  __/  / /___/ /_/ / /_/ / /_/ / /_/ / /_/ /  / /___(__  ) /__/ /_/ / /_/ /  __/
/_/ /_/ /_/\___/  /_____/\__,_/_.___/\__,_/_.___/\__,_/  /_____/____/\___/\__,_/ .___/\___/ 
                                                                              /_/           )";

	/// <summary>
	/// Enum for the input options of the main menu.
	/// </summary>
	enum class E_MENU_COMMAND : char
	{
		MC_START = '1',
		MC_RULES = '2',
		MC_MAPS = '3',
		MC_CREDITS = '4',
		MC_QUIT = '5',	
	};
};

#endif 