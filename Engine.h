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
	CEngine* m_pEngine = nullptr;
	


	const string M_S_INI_CMD = string("The Labubu Escape");
	const string M_S_START_CMD = string("1. Start Game");
	const string M_S_INST_CMD = string("2. Game Instructions");
	const string M_S_CRED_CMD = string("4. Credits");
	const string M_S_EXIT_CMD = string("5. Exit");
	const string M_S_FIN_CMD = string("Application ended...");
	const string M_S_CLS_CMD = string("cls");
	const string M_S_RULE_CMD = string("The Instuctions of the Game:");
	const string M_S_ERR_CMD = string("ERROR: ");
	const string M_S_NOCO_CMD = string(" was no correct command.");
	const string M_S_CRHE_CMD = string("Credits");

	/// <summary>
	/// Enum for the input options of the main menu.
	/// </summary>
	enum class E_MENU_COMMAND : char
	{
		MC_None = 0,
		MC_Start = '1',
		MC_Rules = '2',
		MC_Maps = '3',
		MC_Credits = '4',
		MC_Quit = '5',
		MC_Count 
	};
};

#endif 