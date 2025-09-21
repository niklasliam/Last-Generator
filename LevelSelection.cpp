#include "LevelSelection.h"
#include <iostream>
#include <conio.h>

void CLevelSelection::SelectLevel(void)
{
#ifdef _WIN32
	system("cls");
#endif

	std::cout << M_S_SLCT_CMD << std::endl;
	std::cout << M_S_FRST_CMD << std::endl;
	std::cout << M_S_SCND_CMD << std::endl;
	std::cout << M_S_THRD_CMD << std::endl;
	std::cout << M_S_FRTH_CMD << std::endl;

	while (m_bIsLooping)
	{
		m_cSelectionInput = _getch();

		//A switch case to cover all required cases of input
		switch (static_cast<E_SELECTION_COMMAND>(m_cSelectionInput))
		{
		case E_SELECTION_COMMAND::First:
			m_bIsLooping = false;
			break;

		case E_SELECTION_COMMAND::Second:
			m_bIsLooping = false;
			break;

		case E_SELECTION_COMMAND::Third:
			m_bIsLooping = false;
			break;

		case E_SELECTION_COMMAND::Fourth:
			m_bIsLooping = false;
			break;

		case E_SELECTION_COMMAND::Quit:
			m_bIsLooping = false;
			break;

		default:
#ifdef _WIN32
			system("cls");
#endif

			std::cout << M_S_SLCT_CMD << std::endl;
			std::cout << M_S_FRST_CMD << std::endl;
			std::cout << M_S_SCND_CMD << std::endl;
			std::cout << M_S_THRD_CMD << std::endl;
			std::cout << M_S_FRTH_CMD << std::endl;
			std::cout << std::endl;
			std::cout << M_S_ERR_CMD << m_cSelectionInput << M_S_NOCO_CMD << std::endl;		
			break;
		}
	}
}

void CLevelSelection::InitializeLevel(void)
{
}
