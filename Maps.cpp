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
		case E_MAP_COMMAND::MC_First:
#ifdef _WIN32
			system("cls");
#endif
			std::cout << "1 Test" << std::endl;
			std::cout << "Press 1. to return to map overview selection." << std::endl;
			std::cout << "Press anything else to return to main menu." << std::endl;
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

		case E_MAP_COMMAND::MC_Second:
#ifdef _WIN32
			system("cls");
#endif
			std::cout << "2 Test" << std::endl;
			std::cout << "Press 1. to return to map overview selection." << std::endl;
			std::cout << "Press anything else to return to main menu." << std::endl;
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

		case E_MAP_COMMAND::MC_Third:
#ifdef _WIN32
			system("cls");
#endif
			std::cout << "3 Test" << std::endl;
			std::cout << "Press 1. to return to map overview selection." << std::endl;
			std::cout << "Press anything else to return to main menu." << std::endl;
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

		case E_MAP_COMMAND::MC_Fourth:
#ifdef _WIN32
			system("cls");
#endif
			std::cout << "4 Test" << std::endl;
			std::cout << "Press 1. to return to map overview selection." << std::endl;
			std::cout << "Press anything else to return to main menu." << std::endl;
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

		case E_MAP_COMMAND::MC_Quit:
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
