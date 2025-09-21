#include "Game.h"
#include "StructLibrary.h"
#include <iostream>
#include <map>
#include <queue>

/// <summary>
/// Will create the room according to the measurements, with 
/// the vaults, gens, doors, keypads and killer. 
/// </summary>
void CGame::InitializeRoom(void)
{
	//The players spawn location
	m_iPlayerX = m_iRoomX / 2;
	m_iPlayerY = m_iRoomY / 2;

	//For room creation
	for (int y = 0; y < m_iRoomY; ++y)
	{
		for (int x = 0; x < m_iRoomX; ++x)
		{
			if (y == 0 || y == m_iRoomY - 1)
			{
				m_Room[y][x] = '#'; 
			}

			//The left and right wall of the map
			else if (x == 0 || x == m_iRoomX - 1)
			{
				m_Room[y][x] = 'X'; 
			}

			//The empty default game ground
			else
			{
				m_Room[y][x] = ' '; 
			}

			//Vaults
			m_Structs.m_Vaults.clear();
			//(Horizontal)
			m_Structs.m_Vaults.push_back({ 5, 7, 5, 8, 5, 9 });
			////(Vertical)
			m_Structs.m_Vaults.push_back({ 7, 16, 8, 16, 9, 16 });

			for (auto& vault : m_Structs.m_Vaults)
			{
				m_Room[vault.m_iVaultPosUpY][vault.m_iVaultPosUpX] = 'H';
				m_Room[vault.m_iVaultPosMidY][vault.m_iVaultPosMidX] = 'I';
				m_Room[vault.m_iVaultPosDownY][vault.m_iVaultPosDownX] = 'H';
			}

			//Pallets
			m_Structs.m_Pallets.clear();
			//(Horizontal)
			m_Structs.m_Pallets.push_back({ 12, 12, 12, 13, 12, 14 });
			//(Vertical)
			m_Structs.m_Pallets.push_back({ 3, 15, 4, 15, 5, 15 });

			for (auto& pallet : m_Structs.m_Pallets)
			{
				m_Room[pallet.m_iPalletPosUpY][pallet.m_iPalletPosUpX] = 'R';
				m_Room[pallet.m_iPalletPosMidY][pallet.m_iPalletPosMidX] = 'T';
				m_Room[pallet.m_iPalletPosDownY][pallet.m_iPalletPosDownX] = 'R';
			}

			//Gens
			m_Structs.m_Generators.clear();
			m_Structs.m_Generators.push_back({ 15, 9 });
			m_Structs.m_Generators.push_back({ 10, 5 });

			//Draw the gens
			for (auto& gen : m_Structs.m_Generators)
			{
				m_Room[gen.m_iGenPosY][gen.m_iGenPosX] = 'G';
			}

			//Door
			m_Structs.m_Doors.clear();
			m_Structs.m_Doors.push_back({ 19, 9 });
			m_Structs.m_Doors.push_back({ 3, 19 });

			//Draw the doors
			for (auto& doors : m_Structs.m_Doors)
			{
				m_Room[doors.m_iDoorPosY][doors.m_iDoorPosX] = 'D';
			}

			//Keypad
			m_Structs.m_Keypads.clear();
			m_Structs.m_Keypads.push_back({ 18, 8, 0 });
			m_Structs.m_Keypads.push_back({ 4, 18, 1 });

			//Draw the keypads
			for (auto& keypads : m_Structs.m_Keypads)
			{
				m_Room[keypads.m_iKeyPosY][keypads.m_iKeyPosX] = '*';
			}

			//Killer
			m_Structs.m_Killer = { 2, 2 };
			m_Room[m_Structs.m_Killer.m_iKillerPosY][m_Structs.m_Killer.m_iKillerPosX] = 'K';
		}
	}
}

/// <summary>
/// The BFS that will make the Killer know the fastest route to the player.
/// I used this website https://www.geeksforgeeks.org/dsa/breadth-first-search-or-bfs-for-a-graph/ to understand the BFS
/// and got additional help from Perplexity AI to help me with this part of the code.
/// </summary>
CGame::Node CGame::HuntPlayer()
{
	//The queue for the BFS, saves positions that need to be checked
	std::queue<Node> q;
	//Saves for every position where the killer came from to track the path later on
	std::map<std::pair<int, int>, std::pair<int, int>> parent;

	//The starting node, the current killer position
	Node start = { m_Structs.m_Killer.m_iKillerPosX, m_Structs.m_Killer.m_iKillerPosY };
	//The target node, the player that should be reached
	Node target = { m_iPlayerX, m_iPlayerY };

	//Push start node in queue, initiate BSF
	q.push(start);
	//The parent node to register that it wont go further back
	parent[{start.x, start.y}] = { -1, -1 };

	//The moving directions
	int dx[4] = { 1, -1, 0, 0 };
	int dy[4] = { 0, 0, 1, -1 };

	//As long as there are positions in queue
	while (!q.empty())
	{
		//Get the next position from queue
		Node current = q.front();
		q.pop();

		//Check if the killer reached the player
		if (current.x == target.x && current.y == target.y)
		{
			//Go back step by step until starting node is reached, to get the first step towards plaer
			Node step = current;
			while (parent[{step.x, step.y}] != std::pair<int, int>{start.x, start.y})
			{
				//Get the patent nodes of the current position
				auto p = parent[{step.x, step.y}];
				step = { p.first, p.second };
			}
			//Step is the next position for the killer
			return step;
		}

		//Check all neighbours
		for (int i = 0; i < 4; i++)
		{
			int nx = current.x + dx[i];
			int ny = current.y + dy[i];
			
			//Check if neighbour is inside of valid room
			if (nx >= 0 && nx < m_iRoomX && ny >= 0 && ny < m_iRoomY)
			{
				//Symbol for neigbour spot
				char tile = m_Room[ny][nx];
				//Only enter valid spaces (empty or player)
				if (tile == ' ' || tile == 'P' || tile == 'T')
				{
					auto result = parent.find({ nx, ny });
					//Check if position was already visited
					if (result == parent.end())
					{
						//Save parent nodes for tracking of path 
						parent[{nx, ny}] = { current.x, current.y };
						//Put neighbour in queue for later examination
						q.push({ nx, ny });
					}
				}
			}
		}
	}
	//Killer stands still if no way was found
	return start;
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
		system("cls");
#endif

		//Draw game again after every move
		for (int y = 0; y < m_iRoomY; ++y)
		{
			for (int x = 0; x < m_iRoomX; ++x)
			{
				//Player at position
				if (x == m_iPlayerX && y == m_iPlayerY)
					std::cout << "\033[33m" << u8"⚉" << "\033[0m";
				//The room itself
				else
				{
					if (m_Room[y][x] == 'K') std::cout << "\033[91m" << u8"𔘐" << "\033[0m";
					else if (m_Room[y][x] == 'X' || m_Room[y][x] == '#') std::cout << "\033[90m" << u8"▒" << "\033[0m";
					else if (m_Room[y][x] == 'D') std::cout << "\033[31m" << u8"░" << "\033[0m";
					else if (m_Room[y][x] == 'E') std::cout << "\033[32m" << u8"░" << "\033[0m";
					else if (m_Room[y][x] == 'G') std::cout << "\033[91m" << u8"𔔝" << "\033[0m";
					else if (m_Room[y][x] == 'C') std::cout << "\033[92m" << u8"𔔝" << "\033[0m";
					else if (m_Room[y][x] == '*') std::cout << "\033[91m" << u8"𓐟" << "\033[0m";
					else if (m_Room[y][x] == 'Q') std::cout << "\033[32m" << u8"𓐟" << "\033[0m";
					else if (m_Room[y][x] == 'H') std::cout << "\033[90m" << u8"𖥅" << "\033[0m";
					else if (m_Room[y][x] == 'I') std::cout << "\033[36m" << u8"𖣟" << "\033[0m";
					else if (m_Room[y][x] == 'R') std::cout << "\033[90m" << u8"𖥅" << "\033[0m";
					else if (m_Room[y][x] == 'T') std::cout << "\033[96m" << u8"𖥝" << "\033[0m";

					else std::cout << m_Room[y][x];
				}
			}
			//Break after every line
			std::cout << '\n';
		}

		//To catch the game input that the user enters
		m_cPlayerInput = _getch();

		switch (static_cast<E_GAME_COMMAND>(m_cPlayerInput))
		{
		case E_GAME_COMMAND::Up:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY - 1][m_iPlayerX] == ' ' || m_Room[m_iPlayerY - 1][m_iPlayerX] == 'T') m_iPlayerY--;
			else if (m_Room[m_iPlayerY - 1][m_iPlayerX] == 'I') m_iPlayerY--, m_iPlayerY--;
			break;

		case E_GAME_COMMAND::Down:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY + 1][m_iPlayerX] == ' ' || m_Room[m_iPlayerY + 1][m_iPlayerX] == 'T') m_iPlayerY++;
			else if (m_Room[m_iPlayerY + 1][m_iPlayerX] == 'I') m_iPlayerY++, m_iPlayerY++;
			//To exit through the opened door
			else if (m_Room[m_iPlayerY + 1][m_iPlayerX] == 'E') 
			{ 
				m_bIsLooping = false; 
				GameWon();
			}
			break;

		case E_GAME_COMMAND::Left:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY][m_iPlayerX - 1] == ' ' || m_Room[m_iPlayerY][m_iPlayerX - 1] == 'T') m_iPlayerX--;
			//To vault the obsticale
			else if (m_Room[m_iPlayerY][m_iPlayerX - 1] == 'I') m_iPlayerX--, m_iPlayerX--;
			break;

		case E_GAME_COMMAND::Right:
			m_bPlayerMoved = true;
			if (m_Room[m_iPlayerY][m_iPlayerX + 1] == ' ' || m_Room[m_iPlayerY][m_iPlayerX + 1] == 'T') m_iPlayerX++;
			//To vault the obsticale
			else if (m_Room[m_iPlayerY][m_iPlayerX + 1] == 'I') m_iPlayerX++, m_iPlayerX++;
			//To exit through the opened door
			else if (m_Room[m_iPlayerY][m_iPlayerX + 1] == 'E')
			{
				m_bIsLooping = false;
				GameWon();
			}
			break;

		case E_GAME_COMMAND::Quit:
			m_bIsLooping = false;
			m_bPlayerMoved = false;
			break;

		default:
			m_bPlayerMoved = false;
			break;

		//Default interaction (for gens, and keypads)
		case E_GAME_COMMAND::Interact:

			m_bPlayerMoved = true;
			//For the gens
			for (auto& gen : m_Structs.m_Generators)
			{
				bool isNextToGen =
					(m_iPlayerX == gen.m_iGenPosX && m_iPlayerY == gen.m_iGenPosY - 1) ||
					(m_iPlayerX == gen.m_iGenPosX && m_iPlayerY == gen.m_iGenPosY + 1) ||
					(m_iPlayerX == gen.m_iGenPosX - 1 && m_iPlayerY == gen.m_iGenPosY) ||
					(m_iPlayerX == gen.m_iGenPosX + 1 && m_iPlayerY == gen.m_iGenPosY);

				//Check if player is close and the gen needs to be done
				if (isNextToGen && !gen.m_bIsGenDone)
				{
					//Add progress
					gen.m_iGenProg++;

					//When the gen progress reaches goal progress and is done
					if (gen.m_iGenProg >= gen.m_iGenFin)
					{
						gen.m_bIsGenDone = true;
						m_iFinishedGens++; 
						m_Room[gen.m_iGenPosY][gen.m_iGenPosX] = 'C';
					}

					//When all gens are done, unlock keypads
					if (m_iFinishedGens == m_Structs.m_Generators.size())
					{
						m_bUnlockedKeypads = true;
					}
				}
			}

			//For the keypads
			for (auto& keypads : m_Structs.m_Keypads)
			{
				bool isNextToPad =
					(m_iPlayerX == keypads.m_iKeyPosX && m_iPlayerY == keypads.m_iKeyPosY - 1) ||
					(m_iPlayerX == keypads.m_iKeyPosX && m_iPlayerY == keypads.m_iKeyPosY + 1) ||
					(m_iPlayerX == keypads.m_iKeyPosX - 1 && m_iPlayerY == keypads.m_iKeyPosY) ||
					(m_iPlayerX == keypads.m_iKeyPosX + 1 && m_iPlayerY == keypads.m_iKeyPosY);

				//Check if player is close, the keypads are unlocked and need to be done
				if (isNextToPad && m_bUnlockedKeypads && !keypads.m_bIsKeyDone)
				{
					//Add progress
					keypads.m_iKeyProg++;

					//When the gen progress reaches goal progress and is done
					if (keypads.m_iKeyProg >= keypads.m_iKeyFin)
					{
						keypads.m_bIsKeyDone = true;
						
						//Every keypad has their own door that will be powered
						int doorIndex = keypads.m_iKeyIndex;
						if (doorIndex >= 0 && doorIndex < m_Structs.m_Doors.size())
						{
							CStructLibrary::Door& door = m_Structs.m_Doors[doorIndex];
							door.m_bIsOpen = true;

							m_Room[keypads.m_iKeyPosY][keypads.m_iKeyPosX] = 'Q';
							//Create exit for player
							m_Room[door.m_iDoorPosY][door.m_iDoorPosX] = 'E';
						}
					}
				}
			}

			for (auto& pallets : m_Structs.m_Pallets)
			{
				bool isNextToPallet = 
					(m_iPlayerX == pallets.m_iPalletPosMidX && m_iPlayerY == pallets.m_iPalletPosMidY - 1) ||
					(m_iPlayerX == pallets.m_iPalletPosMidX && m_iPlayerY == pallets.m_iPalletPosMidY + 1) ||
					(m_iPlayerX == pallets.m_iPalletPosMidX - 1 && m_iPlayerY == pallets.m_iPalletPosMidY) ||
					(m_iPlayerX == pallets.m_iPalletPosMidX + 1 && m_iPlayerY == pallets.m_iPalletPosMidY);

				if (isNextToPallet && !pallets.m_bWasDrooped)
				{
					pallets.m_bWasDrooped = true;
					m_Room[pallets.m_iPalletPosMidY][pallets.m_iPalletPosMidX] = 'I';
				}
			}
			break;
		}
		
		if (m_bPlayerMoved)
		{
			//Move killer
			Node nextStep = HuntPlayer();

			for (auto& pallets : m_Structs.m_Pallets)
			{
				//Clear previous space and put pallet back if it was pallet
				if (m_Room[m_Structs.m_Killer.m_iKillerPosY][m_Structs.m_Killer.m_iKillerPosX] == m_Room[pallets.m_iPalletPosMidY][pallets.m_iPalletPosMidX])
				{
					m_Room[m_Structs.m_Killer.m_iKillerPosY][m_Structs.m_Killer.m_iKillerPosX] = 'T';
				}
				else m_Room[m_Structs.m_Killer.m_iKillerPosY][m_Structs.m_Killer.m_iKillerPosX] = ' ';
			}

			//Update killer position
			m_Structs.m_Killer.m_iKillerPosX = nextStep.x;
			m_Structs.m_Killer.m_iKillerPosY = nextStep.y;

			//Draw killer
			m_Room[m_Structs.m_Killer.m_iKillerPosY][m_Structs.m_Killer.m_iKillerPosX] = 'K';

			//Check if game over
			if (m_Structs.m_Killer.m_iKillerPosX == m_iPlayerX && m_Structs.m_Killer.m_iKillerPosY == m_iPlayerY)
			{
				m_bIsLooping = false;
				GameOver();
			}
		}
	}
}

void CGame::GameWon(void)
{
#ifdef _WIN32
	system("cls");
#endif
	std::cout << M_S_WON_CMD << std::endl;
	m_cScreenInput = _getch();
}

void CGame::GameOver(void)
{
#ifdef _WIN32
	system("cls");
#endif
	std::cout << M_S_OVER_CMD << std::endl;
	m_cScreenInput = _getch();
}

