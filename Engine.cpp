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
#else
	system(M_S_CLEAR_CMD);
#endif

	std::cout << M_S_INI_CMD << std::endl;
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << M_S_START_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_INST_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_MAP_CMD << std::endl;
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
		StartGame();
		break;
	}

	//This will display the instructions for the game
	case E_MENU_COMMAND::MC_RULES:
	{
		DisplayInstructions();
		break;
	}

	//This will display the playable maps
	case E_MENU_COMMAND::MC_MAPS:
	{
		DisplayMaps();
		break;
	}

	//This will display the credits
	case E_MENU_COMMAND::MC_CREDITS:
	{
		DisplayCredits();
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
#else
		system(M_S_CLEAR_CMD);
#endif
		//Return when done
		Initialize();
		std::cout << std::endl;
		std::cout << M_S_ERR_CMD << m_cMenuInput << M_S_NOCO_CMD << std::endl;
		break;
	}
	}
}

/// <summary>
/// To start the game loop, by first initializing the option 
/// to chose a map and after that initiating the desired map.
/// </summary>
void CEngine::StartGame(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif

	CLevelSelection* pLevelSelection = nullptr;
	if (pLevelSelection == nullptr) pLevelSelection = new CLevelSelection();

	CStructLibrary::LevelLayout level;
	if (pLevelSelection != nullptr)
	{
		//Player choses map
		if (pLevelSelection->SelectLevel(level))
		{
			CGame* pGame = nullptr;
			if (pGame == nullptr) pGame = new CGame();
			if (pGame != nullptr)
			{
				//The correct level will initialize
				pGame->InitializeRoom(level);
				//The game loop beginns
				pGame->GameLoop();

				delete pGame;
				pGame = nullptr;
			}
			delete pLevelSelection;
			pLevelSelection = nullptr;
		}
	}
	//Return when done
	Initialize();
}

/// <summary>
/// Displays all of the instructions on how the game works.
/// </summary>
void CEngine::DisplayInstructions(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	std::cout << M_S_RULE_CMD;
	std::cout << M_S_TXT1_CMD;
	std::cout << M_S_TXT2_CMD << M_S_SPLR_CMD;
	std::cout << M_S_TXT3_CMD;
	std::cout << M_S_TXT4_CMD << M_S_SGNS_CMD;
	std::cout << M_S_TXT5_CMD;
	std::cout << M_S_TXT6_CMD;
	std::cout << M_S_TXT7_CMD;
	std::cout << M_S_TXT8_CMD << M_S_SLVR_CMD;
	std::cout << M_S_TXT9_CMD << M_S_DRS_CMD << M_S_TXT10_CMD;
	std::cout << M_S_TXT11_CMD;
	std::cout << M_S_TXT12_CMD << M_S_SKLLR_CMD;
	std::cout << M_S_TXT13_CMD;
	std::cout << M_S_TXT14_CMD;
	std::cout << M_S_TXT15_CMD << M_S_SVLT_CMD;
	std::cout << M_S_TXT16_CMD;
	std::cout << M_S_TXT17_CMD;
	std::cout << M_S_TXT18_CMD << M_S_SPLT_CMD;
	std::cout << M_S_TXT19_CMD;
	std::cout << M_S_TXT20_CMD;
	std::cout << M_S_TXT21_CMD;
	std::cout << M_S_TXT22_CMD;
	std::cout << M_S_TXT23_CMD;
	std::cout << M_S_TXT24_CMD;
	std::cout << M_S_PRSS_CMD;
	std::cout << std::endl;
	m_cInstInput = _getch();

	//Return when done
	Initialize();
}

/// <summary>
/// Displays all maps of the game.
/// </summary>
void CEngine::DisplayMaps(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	CMaps* pMaps = nullptr;
	if (pMaps == nullptr) pMaps = new CMaps();
	if (pMaps != nullptr)
	{
		pMaps->DisplayMapSelection();

		delete pMaps;
		pMaps = nullptr;
	}
	//Return when done
	Initialize();
}

/// <summary>
/// Dispalys the credits.
/// </summary>
void CEngine::DisplayCredits(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	std::cout << M_S_CRHE_CMD;
	std::cout << M_S_DVLP_CMD;
	std::cout << M_S_LART_CMD;
	std::cout << M_S_PRSS_CMD;
	m_cInstInput = _getch();

	//Return when done
	Initialize();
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
#else
	system(M_S_CLEAR_CMD);
#endif
	std::cout << M_S_FIN_CMD << std::endl;
}
