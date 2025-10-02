#include "Engine.h"
#include "Game.h"
#include "LevelSelection.h"
#include "Maps.h"
#include <iostream>
#include <windows.h>

/// <summary>
/// Initialize will instantly start up and show the main menu,
/// when the user starts the application 
/// and display the input options for the main menu.
/// </summary>
void CEngine::Initialize(void)
{
	//Activate Unicodes
	SetConsoleOutputCP(CP_UTF8);

#ifdef _WIN32 
	system(M_S_CLS_CMD.c_str());
//#else
//	system("clear");
#endif

	std::cout << M_S_INI_CMD << std::endl;
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << M_S_START_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_INST_CMD << std::endl;
	std::cout << std::endl;
	std::cout << "3. Map Overview" << std::endl;
	std::cout << std::endl;
	std::cout << M_S_CRED_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_EXIT_CMD << std::endl;
	m_bIsRunning = true;
}

/// <summary>
/// The user can now enter input, and the program will act accordingly
/// to the input of the user.
/// </summary>
void CEngine::Run(void)
{
	m_cMenuInput = _getch();

	//A switch case to cover all required cases of input
	switch (static_cast<E_MENU_COMMAND>(m_cMenuInput))
	{

	//This will start the game loop
	case E_MENU_COMMAND::MC_START: 
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#endif
		CLevelSelection selection;
		CStructLibrary::LevelLayout level;
		if (selection.SelectLevel(level))
		{
			CGame* pGame = nullptr;
			if (pGame == nullptr) pGame = new CGame();
			if (pGame != nullptr) 
			{
				pGame->InitializeRoom(level);
				pGame->GameLoop();

				delete pGame;
				pGame = nullptr;
			} 
			
		}
		Initialize();
		break;
	}

	//This will display the instructions for the game
	case E_MENU_COMMAND::MC_RULES:
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#endif
		std::cout << M_S_RULE_CMD << std::endl;
		std::cout << std::endl;
		m_cInstInput = _getch();
		Initialize();
		break;
	}

	//This will display the playable maps
	case E_MENU_COMMAND::MC_MAPS:
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#endif
		CMaps maps;
		maps.DisplayMapSelection();
		Initialize();
		break;
	}

	//This will display the credits
	case E_MENU_COMMAND::MC_CREDITS:
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#endif
		std::cout << M_S_CRHE_CMD << std::endl;
		std::cout << std::endl;
		m_cInstInput = _getch();
		Initialize();
		break;
	}

	//Will break the Run-Loop to initiate Finalize and exit the application
	case E_MENU_COMMAND::MC_QUIT:
	{
		m_bIsRunning = false;
		break;
	}

	//When input is invalid, the user will be notified
	default:
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#endif
		Initialize();
		std::cout << std::endl;
		std::cout << M_S_ERR_CMD << m_cMenuInput << M_S_NOCO_CMD << std::endl;
		break;
	}
	}
}

/// <summary>
/// To check if the application should be running.
/// </summary>
bool CEngine::GetRun(void)
{
	return m_bIsRunning;
}

/// <summary>
/// Will appear when the user closes the application.
/// </summary>
/// <param name=""></param>
void CEngine::Finalize(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#endif
	std::cout << M_S_FIN_CMD << std::endl;
}
