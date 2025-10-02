#include "Maps.h"
#include <iostream>
#include <conio.h>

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
#ifdef _WIN32
			system("cls");
#endif
			DisplayFirstMap();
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

void CMaps::DisplayFirstMap(void)
{
	m_iRoomX = 25;
	m_iRoomY = 20;

	m_Room = std::vector<std::vector<char>>(m_iRoomY, std::vector<char>(m_iRoomX, ' '));

	for (int y = 0; y < m_iRoomY; ++y)
	{
		for (int x = 0; x < m_iRoomX; ++x)
		{
			if (y == 2 && x == 2) m_Room[y][x] = 'K';
			else if (y == 4 && x ==17 || y == 15 && x == 4) m_Room[y][x] = 'G';
			else if (y == 10 && x == 24 || y == 19 && x == 12 || y == 10 && x == 0) m_Room[y][x] = 'D';
			else if (y == 9 && x == 23 || y == 18 && x == 13 || y == 9 && x == 1) m_Room[y][x] = '*';
			else if (y == 0 || y == m_iRoomY - 1 || x == 0 || x == m_iRoomX - 1) m_Room[y][x] = 'X';
			else if (y == 11 && x == 19 || y == 13 && x == 19 || y == 11 && x == 18 ||
					 y == 13 && x == 20 || y == 16 && x == 7 || y == 16 && x == 9 ||
				     y == 16 && x == 10 || y == 3 && x == 12) m_Room[y][x] = 'H';
			else if (y == 12 && x == 19 || y == 16 && x == 8) m_Room[y][x] = 'I';

			//The empty default game ground
			else
			{
				m_Room[y][x] = ' ';
			}

			if (m_Room[y][x] == 'X') std::cout << "\033[90m" << u8"▒" << "\033[0m";
			else if (m_Room[y][x] == 'D') std::cout << "\033[31m" << u8"░" << "\033[0m";
			else std::cout << m_Room[y][x];
		}
		std::cout << std::endl;

	}

	std::cout << std::endl;
	std::cout << "Press 1. to return to map overview selection." << std::endl;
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
