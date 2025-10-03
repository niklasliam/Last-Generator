#include "Maps.h"
#include <iostream>
#include <conio.h>
#include "LevelSelection.h"

void CMaps::DisplayMapSelection(void)
{
	std::cout << "Select one of the following maps to view the specific layout:" << std::endl;
	std::cout << std::endl;
	std::cout << "1: Test" << std::endl;
	std::cout << "2: Test" << std::endl;
	std::cout << "3: Test" << std::endl;
	std::cout << "4: Test" << std::endl;
	std::cout << "5: Return to main menu" << std::endl;

	m_bIsLooping = true;
	ChooseMap();
}

void CMaps::ChooseMap(void)
{
	while (m_bIsLooping)
	{
		m_cMapInput = _getch();

		switch (static_cast<E_MAP_COMMAND>(m_cMapInput))
		{
		case E_MAP_COMMAND::MC_FIRST:
		{
#ifdef _WIN32
			system("cls");
#endif
			m_iRoomX = 25;
			m_iRoomY = 20;
			m_Room = std::vector<std::vector<char>>(m_iRoomY, std::vector<char>(m_iRoomX, ' '));
			for (int y = 0; y < m_iRoomY; ++y)
			{
				for (int x = 0; x < m_iRoomX; ++x)
				{
					if (y == 0 || y == m_iRoomY - 1 || x == 0 || x == m_iRoomX - 1)
					{
						m_Room[y][x] = '#';
					}

					//The empty default game ground
					else
					{
						m_Room[y][x] = ' ';
					}
				}
			}

//			CLevelSelection levelSelection;
//			CStructLibrary::LevelLayout level = levelSelection.InitializeFirstLevel();
//
//			DisplayLevel(level);
//			m_cCheckInput = _getch();
//			if (m_cCheckInput == '1')
//			{
//#ifdef _WIN32
//				system("cls");
//#endif
//				DisplayMapSelection();
//			}
//			else m_bIsLooping = false;
			break;
		}
		case E_MAP_COMMAND::MC_SECOND:
#ifdef _WIN32
			system("cls");
#endif
			DisplaySecondMap();
			m_cCheckInput = _getch();
			if (m_cCheckInput == '1')
			{
#ifdef _WIN32
				system("cls");
#endif
				DisplayMapSelection();
			}
			else m_bIsLooping = false;
			break;

		case E_MAP_COMMAND::MC_THIRD:
#ifdef _WIN32
			system("cls");
#endif
			DisplayThirdMap();
			m_cCheckInput = _getch();
			if (m_cCheckInput == '1')
			{
#ifdef _WIN32
				system("cls");
#endif
				DisplayMapSelection();
			}
			else m_bIsLooping = false;
			break;

		case E_MAP_COMMAND::MC_FOURTH:
#ifdef _WIN32
			system("cls");
#endif
			DisplayFourthMap();
			m_cCheckInput = _getch();
			if (m_cCheckInput == '1')
			{
#ifdef _WIN32
				system("cls");
#endif
				DisplayMapSelection();
			}
			else m_bIsLooping = false;
			break;

		case E_MAP_COMMAND::MC_QUIT:
			m_bIsLooping = false;
			break;

		default:
#ifdef _WIN32
			system("cls");
#endif
			std::cout << "Select one of the follwoing maps to view the specific layout:" << std::endl;
			std::cout << std::endl;
			std::cout << "1: Test" << std::endl;
			std::cout << "2: Test" << std::endl;
			std::cout << "3: Test" << std::endl;
			std::cout << "4: Test" << std::endl;
			std::cout << "5: Return to main menu" << std::endl;
			std::cout << std::endl;
			std::cout << "ERROR: " << m_cMapInput << " is an unvalid input!" << std::endl;
			break;
		}
	}
}

void CMaps::DisplayLevel(const CStructLibrary::LevelLayout& level)
{
	m_iRoomX = level.m_iWidth;
	m_iRoomY = level.m_iHeight;

	m_Room = std::vector<std::vector<char>>(m_iRoomY, std::vector<char>(m_iRoomX, ' '));

	// Killer
	for (auto& killer : level.m_killers)
		m_Room[killer.m_iKillerPosY][killer.m_iKillerPosX] = 'K';

	// Generators
	for (auto& gen : level.m_generators)
		m_Room[gen.m_iGenPosY][gen.m_iGenPosX] = 'G';

	// Doors
	for (auto& door : level.m_doors)
		m_Room[door.m_iDoorPosY][door.m_iDoorPosX] = 'D';

	// Keypads
	for (auto& key : level.m_keypads)
		m_Room[key.m_iKeyPosY][key.m_iKeyPosX] = '*';

	// Walls
	for (auto& wall : level.m_walls)
		m_Room[wall.m_iWallPosY][wall.m_iWallPosX] = 'X';

	// Pallets (mehrere Koordinaten)
	for (auto& pallet : level.m_pallets)
	{
		m_Room[pallet.m_iPalletPosUpY][pallet.m_iPalletPosUpX] = 'H';
		m_Room[pallet.m_iPalletPosMidY][pallet.m_iPalletPosMidX] = 'H';
		m_Room[pallet.m_iPalletPosDownY][pallet.m_iPalletPosDownX] = 'H';
	}

	// Vaults (auch 3 Teile)
	for (auto& vault : level.m_vaults)
	{
		m_Room[vault.m_iVaultPosUpY][vault.m_iVaultPosUpX] = 'I';
		m_Room[vault.m_iVaultPosMidY][vault.m_iVaultPosMidX] = 'I';
		m_Room[vault.m_iVaultPosDownY][vault.m_iVaultPosDownX] = 'I';
	}

	// Ausgabe
	for (int y = 0; y < m_iRoomY; ++y)
	{
		for (int x = 0; x < m_iRoomX; ++x)
		{
			char tile = m_Room[y][x];
			if (tile == 'X') std::cout << "\033[90m" << u8"▒" << "\033[0m";
			else if (tile == 'D') std::cout << "\033[31m" << u8"░" << "\033[0m";
			else std::cout << tile;
		}
		std::cout << std::endl;
	}

	std::cout << "\nPress 1. to return to map overview selection." << std::endl;
	std::cout << "Press anything else to return to main menu." << std::endl;
}

void CMaps::DisplaySecondMap(void)
{
	std::cout << "2 Test" << std::endl;
	std::cout << "Press 1. to return to map overview selection." << std::endl;
	std::cout << "Press anything else to return to main menu." << std::endl;
}

void CMaps::DisplayThirdMap(void)
{
	std::cout << "3 Test" << std::endl;
	std::cout << "Press 1. to return to map overview selection." << std::endl;
	std::cout << "Press anything else to return to main menu." << std::endl;
}

void CMaps::DisplayFourthMap(void)
{
	std::cout << "4 Test" << std::endl;
	std::cout << "Press 1. to return to map overview selection." << std::endl;
	std::cout << "Press anything else to return to main menu." << std::endl;
}
