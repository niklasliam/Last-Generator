#include "Game.h"
#include "StructLibrary.h"
#include "Killer.h"
#include <iostream>


/// <summary>
/// Will create the room according to the measurements, with 
/// the vaults, gens, doors, keypads and killer. 
/// </summary>
void CGame::InitializeRoom(const CStructLibrary::LevelLayout& level)
{
	m_iRoomX = level.m_iWidth;
	m_iRoomY = level.m_iHeight;

	m_Room = std::vector<std::vector<char>>(m_iRoomY, std::vector<char>(m_iRoomX, M_C_EMPT_CMD));

	//Player spawn always in middle
	m_iPlayerX = m_iRoomX / 2;
	m_iPlayerY = m_iRoomY / 2;


	//Level components
	m_generators = level.m_generators;
	m_doors = level.m_doors;
	m_vaults = level.m_vaults;
	m_pallets = level.m_pallets;
	m_walls = level.m_walls;
	m_keypads = level.m_keypads;
	m_killers = level.m_killers;


	//For room creation
	for (int y = 0; y < m_iRoomY; ++y)
	{
		for (int x = 0; x < m_iRoomX; ++x)
		{
			if (y == 0 || y == m_iRoomY - 1 || x == 0 || x == m_iRoomX - 1)
			{
				m_Room[y][x] = M_C_WLL_CMD;
			}

			//The empty default game ground
			else
			{
				m_Room[y][x] = M_C_EMPT_CMD;
			}

			//Define vault 
			for (auto& vault : level.m_vaults)
			{
				m_Room[vault.m_iVaultPosUpY][vault.m_iVaultPosUpX] = M_C_VLTW_CMD;
				m_Room[vault.m_iVaultPosMidY][vault.m_iVaultPosMidX] = M_C_VLT_CMD;
				m_Room[vault.m_iVaultPosDownY][vault.m_iVaultPosDownX] = M_C_VLTW_CMD;
			}

			//Define pallets
			for (auto& pallet : level.m_pallets)
			{
				m_Room[pallet.m_iPalletPosUpY][pallet.m_iPalletPosUpX] = M_C_VLTW_CMD;
				m_Room[pallet.m_iPalletPosMidY][pallet.m_iPalletPosMidX] = M_C_PLTT_CMD;
				m_Room[pallet.m_iPalletPosDownY][pallet.m_iPalletPosDownX] = M_C_VLTW_CMD;
			}

			//Draw Walls
			for (auto& wall : level.m_walls)
			{
				m_Room[wall.m_iWallPosY][wall.m_iWallPosX] = M_C_VLTW_CMD;
			}

			//Draw the gens
			for (auto& gen : level.m_generators)
			{
				m_Room[gen.m_iGenPosY][gen.m_iGenPosX] = M_C_GENS_CMD;
			}

			//Draw the doors
			for (auto& doors : level.m_doors)
			{
				m_Room[doors.m_iDoorPosY][doors.m_iDoorPosX] = M_C_DRS_CMD;
			}

			//Draw the keypads
			for (auto& keypads : level.m_keypads)
			{
				m_Room[keypads.m_iKeyPosY][keypads.m_iKeyPosX] = M_C_LVR_CMD;
			}

			//Killer
			for (auto& killer : level.m_killers)
			{
				m_Room[killer.m_iKillerPosY][killer.m_iKillerPosX] = M_C_KLLR_CMD;
			}
		}
	}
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
#endif

		//Draw game again after every move
		for (int y = 0; y < m_iRoomY; ++y)
		{
			for (int x = 0; x < m_iRoomX; ++x)
			{
				//Player at position
				if (x == m_iPlayerX && y == m_iPlayerY) std::cout << "\033[33m" << u8"⚉" << "\033[0m";
				//The room itself
				else
				{
					if (m_Room[y][x] == M_C_KLLR_CMD) std::cout << "\033[91m" << u8"𔘐" << "\033[0m";
					else if (m_Room[y][x] == M_C_WLL_CMD) std::cout << "\033[90m" << u8"▒" << "\033[0m";
					else if (m_Room[y][x] == M_C_DRS_CMD) std::cout << "\033[31m" << u8"░" << "\033[0m";
					else if (m_Room[y][x] == M_C_DRSD_CMD) std::cout << "\033[32m" << u8"░" << "\033[0m";
					else if (m_Room[y][x] == M_C_GENS_CMD) std::cout << "\033[91m" << u8"𔔝" << "\033[0m";
					else if (m_Room[y][x] == M_C_GNSD_CMD) std::cout << "\033[92m" << u8"𔔝" << "\033[0m";
					else if (m_Room[y][x] == M_C_LVR_CMD) std::cout << "\033[91m" << u8"𓐟" << "\033[0m";
					else if (m_Room[y][x] == M_C_LVRD_CMD) std::cout << "\033[32m" << u8"𓐟" << "\033[0m";
					else if (m_Room[y][x] == M_C_VLTW_CMD) std::cout << "\033[90m" << u8"𖥅" << "\033[0m";
					else if (m_Room[y][x] == M_C_VLT_CMD) std::cout << "\033[36m" << u8"𖣟" << "\033[0m";
					else if (m_Room[y][x] == M_C_PLTT_CMD) std::cout << "\033[96m" << u8"𖥝" << "\033[0m";

					else std::cout << m_Room[y][x];
				}
			}
			//Break after every line
			std::cout << M_C_LNBR_CMD;
		}

		//Game Details
		//First line
		std::cout << std::endl; 
		std::cout << M_S_PLR_CMD;
		std::cout << "\033[33m" << u8"⚉  " << "\033[0m";
		std::cout << M_S_VLTS_CMD;
		std::cout << "\033[36m" << u8"𖣟  " << "\033[0m" << "\033[0m";
		std::cout << M_S_PLTT_CMD;
		std::cout << "\033[96m" << u8"𖥝" << "\033[0m";

		//Second 
		std::cout << std::endl;
		std::cout << std::endl;
		std::cout << M_S_KLLR_CMD;
		std::cout << "\033[91m" << u8"𔘐  " << "\033[0m";
		std::cout << M_S_LVR_CMD;
		std::cout << "\033[91m" << u8"𓐟  " << "\033[0m";
		std::cout << M_S_DRS_CMD;
		std::cout << "\033[31m" << u8"░" << "\033[0m";
		
		//Third Line
		std::cout << std::endl;
		std::cout << std::endl;
		std::cout << m_generators.size() << M_S_XGNS_CMD;
		std::cout << "\033[91m" << u8"𔔝  " << "\033[0m";
		std::cout << m_iFinishedGens << M_S_BCKS_CMD << m_generators.size() << M_S_FNGN_CMD;
		std::cout << "\033[92m" << u8"𔔝 " << "\033[0m";

		//Fourth Line
		std::cout << std::endl;
		std::cout << std::endl;
		std::cout << std::endl;
		std::cout << M_S_QUIT_CMD;

		//To catch the game input that the user enters
		m_cPlayerInput = _getch();

		switch (static_cast<E_GAME_COMMAND>(m_cPlayerInput))
		{
		case E_GAME_COMMAND::GC_Up:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY - 1][m_iPlayerX] == M_C_EMPT_CMD 
			   || m_Room[m_iPlayerY - 1][m_iPlayerX] == M_C_PLTT_CMD) m_iPlayerY--;
			else if (m_Room[m_iPlayerY - 1][m_iPlayerX] == M_C_VLT_CMD) m_iPlayerY -= 2;
			else if (m_Room[m_iPlayerY - 1][m_iPlayerX] == M_C_DRSD_CMD)
			{
				m_bIsLooping = false;
				m_bIsPlayerGone = true;
				GameWon();
			}
			break;

		case E_GAME_COMMAND::GC_Down:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY + 1][m_iPlayerX] == M_C_EMPT_CMD
			   || m_Room[m_iPlayerY + 1][m_iPlayerX] == M_C_PLTT_CMD) m_iPlayerY++;
			else if (m_Room[m_iPlayerY + 1][m_iPlayerX] == M_C_VLT_CMD) m_iPlayerY += 2;
			//To exit through the opened door
			else if (m_Room[m_iPlayerY + 1][m_iPlayerX] == M_C_DRSD_CMD)
			{ 
				m_bIsLooping = false; 
				m_bIsPlayerGone = true;
				GameWon();
			}
			break;

		case E_GAME_COMMAND::GC_Left:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY][m_iPlayerX - 1] == M_C_EMPT_CMD 
			   || m_Room[m_iPlayerY][m_iPlayerX - 1] == M_C_PLTT_CMD) m_iPlayerX--;
			//To vault the obsticle
			else if (m_Room[m_iPlayerY][m_iPlayerX - 1] == M_C_VLT_CMD) m_iPlayerX -= 2;
			else if (m_Room[m_iPlayerY][m_iPlayerX - 1] == M_C_DRSD_CMD)
			{
				m_bIsLooping = false;
				m_bIsPlayerGone = true;
				GameWon();
			}
			break;

		case E_GAME_COMMAND::GC_Right:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY][m_iPlayerX + 1] == M_C_EMPT_CMD
			   || m_Room[m_iPlayerY][m_iPlayerX + 1] == M_C_PLTT_CMD) m_iPlayerX++;
			//To vault the obsticle
			else if (m_Room[m_iPlayerY][m_iPlayerX + 1] == M_C_VLT_CMD) m_iPlayerX += 2;
			//To exit through the opened door
			else if (m_Room[m_iPlayerY][m_iPlayerX + 1] == M_C_DRSD_CMD)
			{
				m_bIsLooping = false;
				m_bIsPlayerGone = true;
				GameWon();
			}
			break;

		case E_GAME_COMMAND::GC_Quit:
			m_bIsLooping = false;
			m_bPlayerMoved = false;
			break;

		//Default interaction (for gens keypads and pallets)
		case E_GAME_COMMAND::GC_Interact:

			m_bPlayerMoved = true;
			//For the gens
			for (auto& gen : m_generators)
			{
				     m_bIsNextToGen =
					(m_iPlayerX == gen.m_iGenPosX && m_iPlayerY == gen.m_iGenPosY - 1) ||
					(m_iPlayerX == gen.m_iGenPosX && m_iPlayerY == gen.m_iGenPosY + 1) ||
					(m_iPlayerX == gen.m_iGenPosX - 1 && m_iPlayerY == gen.m_iGenPosY) ||
					(m_iPlayerX == gen.m_iGenPosX + 1 && m_iPlayerY == gen.m_iGenPosY);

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
						m_Room[gen.m_iGenPosY][gen.m_iGenPosX] = M_C_GNSD_CMD;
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
				    m_bIsNextToPad =
					(m_iPlayerX == keypads.m_iKeyPosX && m_iPlayerY == keypads.m_iKeyPosY - 1) ||
					(m_iPlayerX == keypads.m_iKeyPosX && m_iPlayerY == keypads.m_iKeyPosY + 1) ||
					(m_iPlayerX == keypads.m_iKeyPosX - 1 && m_iPlayerY == keypads.m_iKeyPosY) ||
					(m_iPlayerX == keypads.m_iKeyPosX + 1 && m_iPlayerY == keypads.m_iKeyPosY);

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
						if (doorIndex >= 0 && doorIndex < m_doors.size())
						{
							CStructLibrary::Door& door = m_doors[doorIndex];
							door.m_bIsOpen = true;

							m_Room[keypads.m_iKeyPosY][keypads.m_iKeyPosX] = M_C_LVRD_CMD;
							//Create exit for player
							m_Room[door.m_iDoorPosY][door.m_iDoorPosX] = M_C_DRSD_CMD;
						}
					}
				}
			}

			//Define the pallets
			for (auto& pallets : m_pallets)
			{
				    m_bIsNextToPallet = 
					(m_iPlayerX == pallets.m_iPalletPosMidX && m_iPlayerY == pallets.m_iPalletPosMidY - 1) ||
					(m_iPlayerX == pallets.m_iPalletPosMidX && m_iPlayerY == pallets.m_iPalletPosMidY + 1) ||
					(m_iPlayerX == pallets.m_iPalletPosMidX - 1 && m_iPlayerY == pallets.m_iPalletPosMidY) ||
					(m_iPlayerX == pallets.m_iPalletPosMidX + 1 && m_iPlayerY == pallets.m_iPalletPosMidY);

				if (m_bIsNextToPallet && !pallets.m_bWasDrooped)
				{
					pallets.m_bWasDrooped = true;
					m_Room[pallets.m_iPalletPosMidY][pallets.m_iPalletPosMidX] = M_C_VLT_CMD;
				}
			}
			break;

		default:
			m_bPlayerMoved = false;
			break;
		}
		
		
		//Create the killer logic that will hunt the player
		CKiller killer;
		for (auto& killerStruct : m_killers)
		{
			if (m_bPlayerMoved)
			{
				//Save the last position of the killer
				m_Room[killerStruct.m_iKillerPosY][killerStruct.m_iKillerPosX] = killerStruct.m_cLastTile;

				//The next step for the killer will be determined
				CKiller::Node nextStep = killer.HuntPlayer(m_Room,
					m_iRoomX,
					m_iRoomY,
					m_iPlayerX,
					m_iPlayerY,
					m_structs,
					killerStruct);

				//Before stepping onto the next tile, the killer "remembers" what kind of tile it steps on
				killerStruct.m_cLastTile = m_Room[nextStep.y][nextStep.x];

				//Update the killer position
				killerStruct.m_iKillerPosX = nextStep.x;
				killerStruct.m_iKillerPosY = nextStep.y;

				//Draw the killer at the new position
				m_Room[killerStruct.m_iKillerPosY][killerStruct.m_iKillerPosX] = M_C_KLLR_CMD;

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
}

void CGame::GameWon(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#endif
	std::cout << M_S_WON_CMD << std::endl;
	m_cScreenInput = _getch();
}

void CGame::GameOver(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#endif
	std::cout << M_S_OVER_CMD << std::endl;
	m_cScreenInput = _getch();
}

