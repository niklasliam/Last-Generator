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
	bool GetRun(void);
	void Finalize(void);

private:
	bool m_bIsRunning = false;
	char m_cMenuInput = ' ';
	char m_cInstInput = ' ';
	


	const string M_S_START_CMD = string("1. Start Game");
	const string M_S_INST_CMD = string("2. Game Instructions");
	const string M_S_MAP_CMD = string("3. Map Overview");
	const string M_S_CRED_CMD = string("4. Credits");
	const string M_S_EXIT_CMD = string("5. Exit");
	const string M_S_FIN_CMD = string("Application ended...");
	const string M_S_CLS_CMD = string("cls");
	const string M_S_RULE_CMD = string("The Instructions of the Game:");
	const string M_S_ERR_CMD = string("ERROR: ");
	const string M_S_NOCO_CMD = string(" was no correct command.");
	const string M_S_CRHE_CMD = string("Credits:");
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