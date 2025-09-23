#include "LevelSelection.h"
#include <iostream>
#include <conio.h>

bool CLevelSelection::SelectLevel(CStructLibrary::LevelLayout& level)
{
#ifdef _WIN32
	system("cls");
#endif

	std::cout << M_S_SLCT_CMD << std::endl;
	std::cout << M_S_FRST_CMD << std::endl;
	std::cout << M_S_SCND_CMD << std::endl;
	std::cout << M_S_THRD_CMD << std::endl;
	std::cout << M_S_FRTH_CMD << std::endl;

	m_bIsLooping = true;

	while (m_bIsLooping)
	{
		m_cSelectionInput = _getch();

		//A switch case to cover all required cases of input
		switch (static_cast<E_SELECTION_COMMAND>(m_cSelectionInput))
		{
		case E_SELECTION_COMMAND::First:
			m_bIsLooping = false;
			level = InitializeFirstLevel();
			return true;

		case E_SELECTION_COMMAND::Second:
			m_bIsLooping = false;
			level = InitializeSecondLevel();
			return true;

		case E_SELECTION_COMMAND::Third:
			m_bIsLooping = false;
			level = InitializeThirdLevel();
			return true;

		case E_SELECTION_COMMAND::Fourth:
			m_bIsLooping = false;
			level = InitializeFourthLevel();
			return true;

		case E_SELECTION_COMMAND::Quit:
			m_bIsLooping = false;
			return false;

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
	//When nothing selected for fall back
	return false;
}

CStructLibrary::LevelLayout CLevelSelection::InitializeFirstLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 20;
	level.m_iHeight = 20;

	// Vaults
	level.m_Vaults.push_back({ 5, 7, 5, 8, 5, 9 });
	level.m_Vaults.push_back({ 7, 16, 8, 16, 9, 16 });

	// Pallets
	level.m_Pallets.push_back({ 12, 12, 12, 13, 12, 14 });
	level.m_Pallets.push_back({ 3, 15, 4, 15, 5, 15 });

	// Generators
	level.m_Generators.push_back({ 15, 9 });
	level.m_Generators.push_back({ 10, 5 });

	// Doors
	level.m_Doors.push_back({ 19, 9 });
	level.m_Doors.push_back({ 3, 19 });

	// Keypads
	level.m_Keypads.push_back({ 18, 8, 0 });
	level.m_Keypads.push_back({ 4, 18, 1 });

	// Killer
	level.m_Killer = { 2, 2 };

	return level;
}

CStructLibrary::LevelLayout CLevelSelection::InitializeSecondLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 20;
	level.m_iHeight = 20;

	// Vaults
	level.m_Vaults.push_back({ 5, 7, 5, 8, 5, 9 });
	level.m_Vaults.push_back({ 7, 16, 8, 16, 9, 16 });

	// Pallets
	level.m_Pallets.push_back({ 12, 12, 12, 13, 12, 14 });
	level.m_Pallets.push_back({ 3, 15, 4, 15, 5, 15 });

	// Generators
	level.m_Generators.push_back({ 15, 9 });
	level.m_Generators.push_back({ 10, 5 });

	// Doors
	level.m_Doors.push_back({ 19, 9 });
	level.m_Doors.push_back({ 3, 19 });

	// Keypads
	level.m_Keypads.push_back({ 18, 8, 0 });
	level.m_Keypads.push_back({ 4, 18, 1 });

	// Killer
	level.m_Killer = { 2, 2 };

	return level;
}

CStructLibrary::LevelLayout CLevelSelection::InitializeThirdLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 20;
	level.m_iHeight = 20;

	// Vaults
	level.m_Vaults.push_back({ 5, 7, 5, 8, 5, 9 });
	level.m_Vaults.push_back({ 7, 16, 8, 16, 9, 16 });

	// Pallets
	level.m_Pallets.push_back({ 12, 12, 12, 13, 12, 14 });
	level.m_Pallets.push_back({ 3, 15, 4, 15, 5, 15 });

	// Generators
	level.m_Generators.push_back({ 15, 9 });
	level.m_Generators.push_back({ 10, 5 });

	// Doors
	level.m_Doors.push_back({ 19, 9 });
	level.m_Doors.push_back({ 3, 19 });

	// Keypads
	level.m_Keypads.push_back({ 18, 8, 0 });
	level.m_Keypads.push_back({ 4, 18, 1 });

	// Killer
	level.m_Killer = { 2, 2 };

	return level;
}

CStructLibrary::LevelLayout CLevelSelection::InitializeFourthLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 20;
	level.m_iHeight = 20;

	// Vaults
	level.m_Vaults.push_back({ 5, 7, 5, 8, 5, 9 });
	level.m_Vaults.push_back({ 7, 16, 8, 16, 9, 16 });

	// Pallets
	level.m_Pallets.push_back({ 12, 12, 12, 13, 12, 14 });
	level.m_Pallets.push_back({ 3, 15, 4, 15, 5, 15 });

	// Generators
	level.m_Generators.push_back({ 15, 9 });
	level.m_Generators.push_back({ 10, 5 });

	// Doors
	level.m_Doors.push_back({ 19, 9 });
	level.m_Doors.push_back({ 3, 19 });

	// Keypads
	level.m_Keypads.push_back({ 18, 8, 0 });
	level.m_Keypads.push_back({ 4, 18, 1 });

	// Killer
	level.m_Killer = { 2, 2 };

	return level;
}

