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
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#endif
		CLevelSelection* pLevelSelection = nullptr;
		if (pLevelSelection == nullptr) pLevelSelection = new CLevelSelection();

		CStructLibrary::LevelLayout level;
		if (pLevelSelection != nullptr)
		{
			if (pLevelSelection->SelectLevel(level))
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
				delete pLevelSelection;
				pLevelSelection = nullptr;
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
		std::cout << M_S_RULE_CMD;
		std::cout << "\n\n" "Welcome to the Labubu Escape!";
		std::cout << "\n" "You will take control of the Player " << "'P', ";
		std::cout << "using the W,A,S,D, keys to move around and the Spacebar to interact.";
		std::cout << "\n" "Your goal is to escape. You will achieve that by repairing all of the Generators " << "'G' ";
		std::cout << "\n" "that are scattered across the map. Each Generator is repaired by standing right next"; 
		std::cout << "\n" "to them, while pressing the interaction key. ";
		std::cout << "Be carefull though, as interacting will count as moving!";
		std::cout << "\n" "Once all Generators have been repaired you will have to pull a Lever " << "'L',";
		std::cout << "\n" "three times to open the associated Door " << "'D', " << "and leave.";
		std::cout << "\n" "There is a danger though, as you will try to get done with all of these tasks, ";
		std::cout << "\n" "you will be constantly hunted by an evil Labubu, " << "'K'.";
		std::cout << "\n" "If the Labubu catches you in any way, you will immediately go game over.";
		std::cout << "\n" "To prevent this from happening you have a way of building up distance.";
		std::cout << "\n" "Across the whole map there will be vaults " << "'V', ";
		std::cout << "that you can use to jump across a wall.";
		std::cout << "\n" "The Labubu will not be able to do the same and as a result, will have to walk around.";
		std::cout << "\n" "But that's not all, there will also be Pallets " << "'T'.";
		std::cout << "You and the Labubu will be able to go through those kind of tiles";
		std::cout << "\n" "Standing right next to a Pallet and using the interaction key, ";
		std::cout << "will cause it to fall down.";
		std::cout << "\n" "From this point on, it can be used as a vault.";
		std::cout << "\n\n" "Hint: Using the interaction key without an interactable on purpose, ";
		std::cout << "might prove helpfull at times.";
		std::cout << "\n\n\n" "Press any key to return to main menu";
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
		std::cout << M_S_CRHE_CMD;
		std::cout << "\n\n" "Developer- Niklas Mosbach";
		std::cout << "\n\n" "Labubu ASCII-Art- anonymous submitter";
		std::cout << "\n\n\n" "Press any key to return to main menu";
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
