#include "Game.h"
#include "StructLibrary.h"
#include "Killer.h"
#include <iostream>


/// <summary>
/// Will create the room according to the measurements, with 
/// the vaults, gens, doors, keypads and killer. 
/// </summary>
void CGame::InitializeRoom(const CStructLibrary::LevelLayout& a_level)
{
	m_iRoomX = a_level.m_iWidth;
	m_iRoomY = a_level.m_iHeight;

	m_cRoom = std::vector<std::vector<char>>(m_iRoomY, std::vector<char>(m_iRoomX, M_C_EMPT_CMD));

	//Player spawn always in middle
	m_iPlayerX = m_iRoomX / M_I_VALUE_TWO;
	m_iPlayerY = m_iRoomY / M_I_VALUE_TWO;


	//Level components
	m_generators = a_level.m_generators;
	m_doors = a_level.m_doors;
	m_vaults = a_level.m_vaults;
	m_pallets = a_level.m_pallets;
	m_walls = a_level.m_walls;
	m_keypads = a_level.m_keypads;
	m_killers = a_level.m_killers;


	//For room creation
	CreateRoom(a_level);
}

/// <summary>
/// The game loop of the game itself, the player can make their decision what to do next.
/// The player with the interaction possibilitys, the logic for the gens, doors and keypads
/// and the moves of the killer are managed here.
/// </summary>
void CGame::GameLoop(void)
{
	m_bIsLooping = true;

	//Only loop when game is still in progress
	while (m_bIsLooping)
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#else
		system(M_S_CLEAR_CMD);
#endif

		//Draw game again after every move
		DrawGame();

		//Game Details
		GameDetails();

		//The controls for the player
		PlayerInput();
				
		//Create the killer logic that will hunt the player
		InitiateKillerLogic();		
	}
}

/// <summary>
/// Based on given level data, this will create the room,
/// accordingd to the layout with it's components.
/// </summary>
/// <param name="level">All of the levels components including their position</param>
void CGame::CreateRoom(const CStructLibrary::LevelLayout& a_level)
{
	//Define the room
	for (int y = M_I_VALUE_ZERO; y < m_iRoomY; ++y)
	{
		for (int x = M_I_VALUE_ZERO; x < m_iRoomX; ++x)
		{
			if (y == M_I_VALUE_ZERO || y == m_iRoomY - M_I_VALUE_ONE || x == M_I_VALUE_ZERO || x == m_iRoomX - M_I_VALUE_ONE)
			{
				m_cRoom[y][x] = M_C_WLL_CMD;
			}

			//The empty default game ground
			else
			{
				m_cRoom[y][x] = M_C_EMPT_CMD;
			}

			//Define vault 
			for (auto& vault : a_level.m_vaults)
			{
				m_cRoom[vault.m_iVaultPosUpY][vault.m_iVaultPosUpX] = M_C_VLTW_CMD;
				m_cRoom[vault.m_iVaultPosMidY][vault.m_iVaultPosMidX] = M_C_VLT_CMD;
				m_cRoom[vault.m_iVaultPosDownY][vault.m_iVaultPosDownX] = M_C_VLTW_CMD;
			}

			//Define pallets
			for (auto& pallet : a_level.m_pallets)
			{
				m_cRoom[pallet.m_iPalletPosUpY][pallet.m_iPalletPosUpX] = M_C_VLTW_CMD;
				m_cRoom[pallet.m_iPalletPosMidY][pallet.m_iPalletPosMidX] = M_C_PLTT_CMD;
				m_cRoom[pallet.m_iPalletPosDownY][pallet.m_iPalletPosDownX] = M_C_VLTW_CMD;
			}

			//Draw Walls
			for (auto& wall : a_level.m_walls)
			{
				m_cRoom[wall.m_iWallPosY][wall.m_iWallPosX] = M_C_VLTW_CMD;
			}

			//Draw the gens
			for (auto& gen : a_level.m_generators)
			{
				m_cRoom[gen.m_iGenPosY][gen.m_iGenPosX] = M_C_GENS_CMD;
			}

			//Draw the doors
			for (auto& doors : a_level.m_doors)
			{
				m_cRoom[doors.m_iDoorPosY][doors.m_iDoorPosX] = M_C_DRS_CMD;
			}

			//Draw the keypads
			for (auto& keypads : a_level.m_keypads)
			{
				m_cRoom[keypads.m_iKeyPosY][keypads.m_iKeyPosX] = M_C_LVR_CMD;
			}

			//Killer
			for (auto& killer : a_level.m_killers)
			{
				m_cRoom[killer.m_iKillerPosY][killer.m_iKillerPosX] = M_C_KLLR_CMD;
			}
		}
	}
}

/// <summary>
/// This is responsible for printing 
/// the whole room, according to the data.
/// </summary>
void CGame::DrawGame(void)
{
	for (int y = M_I_VALUE_ZERO; y < m_iRoomY; ++y)
	{
		for (int x = M_I_VALUE_ZERO; x < m_iRoomX; ++x)
		{
			//Player at position
			if (x == m_iPlayerX && y == m_iPlayerY) std::cout << M_S_SPLR_CMD;

			//The room and components itself
			else
			{
				if (m_cRoom[y][x] == M_C_KLLR_CMD) std::cout << M_S_SKLLR_CMD;
				else if (m_cRoom[y][x] == M_C_WLL_CMD) std::cout << M_S_SWLL_CMD;
				else if (m_cRoom[y][x] == M_C_DRS_CMD) std::cout << M_S_SDRS_CMD;
				else if (m_cRoom[y][x] == M_C_DRSD_CMD) std::cout << M_S_SDRSD_CMD;
				else if (m_cRoom[y][x] == M_C_GENS_CMD) std::cout << M_S_SGNS_CMD;
				else if (m_cRoom[y][x] == M_C_GNSD_CMD) std::cout << M_S_SGNSD_CMD;
				else if (m_cRoom[y][x] == M_C_LVR_CMD) std::cout << M_S_SLVR_CMD;
				else if (m_cRoom[y][x] == M_C_LVRD_CMD) std::cout << M_S_SLVRD_CMD;
				else if (m_cRoom[y][x] == M_C_VLTW_CMD) std::cout << M_S_SVLTW_CMD;
				else if (m_cRoom[y][x] == M_C_VLT_CMD) std::cout << M_S_SVLT_CMD;
				else if (m_cRoom[y][x] == M_C_PLTT_CMD) std::cout << M_S_SPLTT_CMD;

				else std::cout << m_cRoom[y][x];
			}
		}
		//Break after every line
		std::cout << M_C_LNBR_CMD;
	}
}

/// <summary>
/// These are the game details that are printed beneath 
/// the actual game, to give the player a little help.
/// </summary>
void CGame::GameDetails(void)
{
	//First line
	std::cout << std::endl;
	std::cout << M_S_PLR_CMD;
	std::cout << M_S_SPLRS_CMD;
	std::cout << M_S_VLTS_CMD;
	std::cout << M_S_SVLTSS_CMD;
	std::cout << M_S_PLTT_CMD;
	std::cout << M_S_SPLTSS_CMD;

	//Second 
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << M_S_KLLR_CMD;
	std::cout << M_S_SKLLRS_CMD;
	std::cout << M_S_LVR_CMD;
	std::cout << M_S_SLVRS_CMD;
	std::cout << M_S_DRS_CMD;
	std::cout << M_S_SDRSS_CMD;

	//Third Line
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << m_generators.size() << M_S_XGNS_CMD;
	std::cout << M_S_SXGNSS_CMD;
	std::cout << m_iFinishedGens << M_S_BCKS_CMD << m_generators.size() << M_S_FNGN_CMD;
	std::cout << M_S_SBCKSS_CMD;

	//Fourth Line
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << M_S_QUIT_CMD;
}

/// <summary>
/// The player input is defined here, every possible action 
/// the player can take is defined by the follwoing switch case.
/// </summary>
void CGame::PlayerInput(void)
{
	//To catch the game input that the user enters
	m_cPlayerInput = _getch();

	switch (static_cast<E_GAME_COMMAND>(m_cPlayerInput))
	{
	case E_GAME_COMMAND::GC_Up:
		m_bPlayerMoved = true;
		//Default move up
		if (m_cRoom[m_iPlayerY - M_I_VALUE_ONE][m_iPlayerX] == M_C_EMPT_CMD
			|| m_cRoom[m_iPlayerY - M_I_VALUE_ONE][m_iPlayerX] == M_C_PLTT_CMD) m_iPlayerY--;
		//When the player vaults up
		else if (m_cRoom[m_iPlayerY - M_I_VALUE_ONE][m_iPlayerX] == M_C_VLT_CMD) m_iPlayerY -= M_I_VALUE_TWO;
		//When the player enters the valid exit the game is won
		else if (m_cRoom[m_iPlayerY - M_I_VALUE_ONE][m_iPlayerX] == M_C_DRSD_CMD)
		{
			m_bIsLooping = false;
			//Killer needs to be informed that the player is not killable anymore
			m_bIsPlayerGone = true;
			GameWon();
		}
		break;

	case E_GAME_COMMAND::GC_Down:
		m_bPlayerMoved = true;
		if (m_cRoom[m_iPlayerY + M_I_VALUE_ONE][m_iPlayerX] == M_C_EMPT_CMD
			|| m_cRoom[m_iPlayerY + M_I_VALUE_ONE][m_iPlayerX] == M_C_PLTT_CMD) m_iPlayerY++;
		else if (m_cRoom[m_iPlayerY + M_I_VALUE_ONE][m_iPlayerX] == M_C_VLT_CMD) m_iPlayerY += M_I_VALUE_TWO;
		//To exit through the opened door
		else if (m_cRoom[m_iPlayerY + M_I_VALUE_ONE][m_iPlayerX] == M_C_DRSD_CMD)
		{
			m_bIsLooping = false;
			m_bIsPlayerGone = true;
			GameWon();
		}
		break;

	case E_GAME_COMMAND::GC_Left:
		m_bPlayerMoved = true;
		if (m_cRoom[m_iPlayerY][m_iPlayerX - M_I_VALUE_ONE] == M_C_EMPT_CMD
			|| m_cRoom[m_iPlayerY][m_iPlayerX - M_I_VALUE_ONE] == M_C_PLTT_CMD) m_iPlayerX--;
		//To vault the obsticle
		else if (m_cRoom[m_iPlayerY][m_iPlayerX - M_I_VALUE_ONE] == M_C_VLT_CMD) m_iPlayerX -= M_I_VALUE_TWO;
		else if (m_cRoom[m_iPlayerY][m_iPlayerX - M_I_VALUE_ONE] == M_C_DRSD_CMD)
		{
			m_bIsLooping = false;
			m_bIsPlayerGone = true;
			GameWon();
		}
		break;

	case E_GAME_COMMAND::GC_Right:
		m_bPlayerMoved = true;
		if (m_cRoom[m_iPlayerY][m_iPlayerX + M_I_VALUE_ONE] == M_C_EMPT_CMD
			|| m_cRoom[m_iPlayerY][m_iPlayerX + M_I_VALUE_ONE] == M_C_PLTT_CMD) m_iPlayerX++;
		//To vault the obsticle
		else if (m_cRoom[m_iPlayerY][m_iPlayerX + M_I_VALUE_ONE] == M_C_VLT_CMD) m_iPlayerX += M_I_VALUE_TWO;
		//To exit through the opened door
		else if (m_cRoom[m_iPlayerY][m_iPlayerX + M_I_VALUE_ONE] == M_C_DRSD_CMD)
		{
			m_bIsLooping = false;
			m_bIsPlayerGone = true;
			GameWon();
		}
		break;

		//The player can quit the game and return to main menu at any time 
	case E_GAME_COMMAND::GC_Quit:
		m_bIsLooping = false;
		m_bPlayerMoved = false;
		break;

		//Default interaction (for gens keypads and pallets)
	case E_GAME_COMMAND::GC_Interact:
		PlayerInteraction();
		break;

		//When the player enters an invalid input it doesnt count as a move
	default:
		m_bPlayerMoved = false;
		break;
	}
}

/// <summary>
/// Every possible interaction the player can take is defined here, this part 
/// of the switch case was sepereated and put into an own method, due to its length.
/// </summary>
void CGame::PlayerInteraction(void)
{
	m_bPlayerMoved = true;

	//For the gens
	for (auto& gen : m_generators)
	{
		//Is player next to a gen
		m_bIsNextToGen =
			(m_iPlayerX == gen.m_iGenPosX && m_iPlayerY == gen.m_iGenPosY - M_I_VALUE_ONE) ||
			(m_iPlayerX == gen.m_iGenPosX && m_iPlayerY == gen.m_iGenPosY + M_I_VALUE_ONE) ||
			(m_iPlayerX == gen.m_iGenPosX - M_I_VALUE_ONE && m_iPlayerY == gen.m_iGenPosY) ||
			(m_iPlayerX == gen.m_iGenPosX + M_I_VALUE_ONE && m_iPlayerY == gen.m_iGenPosY);

		//Check if player is close and the gen needs to be done
		if (m_bIsNextToGen && !gen.m_bIsGenDone)
		{
			//Add progress
			gen.m_iGenProg++;

			//When the gen progress reaches goal progress and is done
			if (gen.m_iGenProg >= gen.m_iGenFin)
			{
				gen.m_bIsGenDone = true;
				m_iFinishedGens++;
				m_cRoom[gen.m_iGenPosY][gen.m_iGenPosX] = M_C_GNSD_CMD;
			}

			//When all gens are done, unlock keypads
			if (m_iFinishedGens == m_generators.size())
			{
				m_bUnlockedKeypads = true;
			}
		}
	}

	//For the keypads
	for (auto& keypads : m_keypads)
	{
		//Is player next to a keypad
		m_bIsNextToPad =
			(m_iPlayerX == keypads.m_iKeyPosX && m_iPlayerY == keypads.m_iKeyPosY - M_I_VALUE_ONE) ||
			(m_iPlayerX == keypads.m_iKeyPosX && m_iPlayerY == keypads.m_iKeyPosY + M_I_VALUE_ONE) ||
			(m_iPlayerX == keypads.m_iKeyPosX - M_I_VALUE_ONE && m_iPlayerY == keypads.m_iKeyPosY) ||
			(m_iPlayerX == keypads.m_iKeyPosX + M_I_VALUE_ONE && m_iPlayerY == keypads.m_iKeyPosY);

		//Check if player is close, the keypads are unlocked and need to be done
		if (m_bIsNextToPad && m_bUnlockedKeypads && !keypads.m_bIsKeyDone)
		{
			//Add progress
			keypads.m_iKeyProg++;

			//When the gen progress reaches goal progress and is done
			if (keypads.m_iKeyProg >= keypads.m_iKeyFin)
			{
				keypads.m_bIsKeyDone = true;

				//Every keypad has their own door that will be powered
				int doorIndex = keypads.m_iKeyIndex;
				if (doorIndex >= M_I_VALUE_ZERO && doorIndex < m_doors.size())
				{
					//Every door has its own keypad
					CStructLibrary::Door& door = m_doors[doorIndex];
					door.m_bIsOpen = true;

					m_cRoom[keypads.m_iKeyPosY][keypads.m_iKeyPosX] = M_C_LVRD_CMD;
					//Create exit for player
					m_cRoom[door.m_iDoorPosY][door.m_iDoorPosX] = M_C_DRSD_CMD;
				}
			}
		}
	}

	//Define the pallets
	for (auto& pallets : m_pallets)
	{
		//Is player next to a pallet
		m_bIsNextToPallet =
			(m_iPlayerX == pallets.m_iPalletPosMidX && m_iPlayerY == pallets.m_iPalletPosMidY - M_I_VALUE_ONE) ||
			(m_iPlayerX == pallets.m_iPalletPosMidX && m_iPlayerY == pallets.m_iPalletPosMidY + M_I_VALUE_ONE) ||
			(m_iPlayerX == pallets.m_iPalletPosMidX - M_I_VALUE_ONE && m_iPlayerY == pallets.m_iPalletPosMidY) ||
			(m_iPlayerX == pallets.m_iPalletPosMidX + M_I_VALUE_ONE && m_iPlayerY == pallets.m_iPalletPosMidY);

		//Pallets can only be dropped once
		if (m_bIsNextToPallet && !pallets.m_bWasDrooped)
		{
			pallets.m_bWasDrooped = true;
			m_cRoom[pallets.m_iPalletPosMidY][pallets.m_iPalletPosMidX] = M_C_VLT_CMD;
		}
	}
}

/// <summary>
/// This will impliment the killer logic to make the killer
/// always chose the closest step torwards the player.
/// </summary>
void CGame::InitiateKillerLogic(void)
{
	CKiller* pKiller = nullptr;
	if (pKiller == nullptr) pKiller = new CKiller();

	for (auto& killerStruct : m_killers)
	{
		if (m_bPlayerMoved)
		{
			//Save the last position of the killer
			m_cRoom[killerStruct.m_iKillerPosY][killerStruct.m_iKillerPosX] = killerStruct.m_cLastTile;

			if (pKiller != nullptr)
			{
				//The next step for the killer will be determined
				CKiller::Node nextStep = pKiller->HuntPlayer(m_cRoom,
					m_iRoomX,
					m_iRoomY,
					m_iPlayerX,
					m_iPlayerY,
					m_structs,
					killerStruct);

				//Before stepping onto the next tile, the killer "remembers" what kind of tile it steps on
				killerStruct.m_cLastTile = m_cRoom[nextStep.y][nextStep.x];

				//Update the killer position
				killerStruct.m_iKillerPosX = nextStep.x;
				killerStruct.m_iKillerPosY = nextStep.y;

				//Draw the killer at the new position
				m_cRoom[killerStruct.m_iKillerPosY][killerStruct.m_iKillerPosX] = M_C_KLLR_CMD;

				//Initiate the game over when the killer reaches the player position
				if (killerStruct.m_iKillerPosX == m_iPlayerX && killerStruct.m_iKillerPosY == m_iPlayerY && !m_bIsPlayerGone)
				{
					m_bIsLooping = false;
					GameOver();
					break;
				}
			}
		}
	}
	//Gets deleted outside of loop
	if (pKiller != nullptr)
	{

		delete pKiller;
		pKiller = nullptr;
	}
}

/// <summary>
/// This will be displayed when the player beats the level.
/// </summary>
void CGame::GameWon(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	std::cout << M_S_WON_CMD << std::endl;
	m_cScreenInput = _getch();
}

/// <summary>
/// This will be displayed when the player gets caught by the kiler.
/// </summary>
void CGame::GameOver(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	std::cout << M_S_OVER_CMD << std::endl;
	m_cScreenInput = _getch();
}

