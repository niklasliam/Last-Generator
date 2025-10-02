#include "LevelSelection.h"
#include <iostream>
#include <conio.h>

/// <summary>
/// This will present the user with an option to chose between different levels,
/// that can be selected by desire.
/// </summary>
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
		case E_SELECTION_COMMAND::SC_FIRST:
			m_bIsLooping = false;
			level = InitializeFirstLevel();
			return true;

		case E_SELECTION_COMMAND::SC_SECOND:
			m_bIsLooping = false;
			level = InitializeSecondLevel();
			return true;

		case E_SELECTION_COMMAND::SC_THIRD:
			m_bIsLooping = false;
			level = InitializeThirdLevel();
			return true;

		case E_SELECTION_COMMAND::SC_FOURTH:
			m_bIsLooping = false;
			level = InitializeFourthLevel();
			return true;

		case E_SELECTION_COMMAND::SC_QUIT:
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

	//When nothing is selected for fall back
	return false;
}

/// <summary>
/// The Layout for the first level.
/// </summary>
CStructLibrary::LevelLayout CLevelSelection::InitializeFirstLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 25;
	level.m_iHeight = 20;

	//Vaults
	level.m_vaults.push_back({ 19, 11, 19, 12, 19, 13 });
	level.m_walls.push_back({ 18, 11 });
	level.m_walls.push_back({ 20, 13 });

	level.m_vaults.push_back({ 7, 16, 8, 16, 9, 16 });
	level.m_walls.push_back({ 10, 16 });


	//Pallets
	level.m_pallets.push_back({ 12, 3, 12, 4, 12, 5 });
	level.m_walls.push_back({ 12, 2 });
	level.m_walls.push_back({ 12, 1 });

	//Generators
	level.m_generators.push_back({ 17, 4 });
	level.m_generators.push_back({ 4, 15 });

	//Doors
	level.m_doors.push_back({ 24, 10 });
	level.m_doors.push_back({ 12, 19 });
	level.m_doors.push_back({ 0, 10 });

	//Keypads
	level.m_keypads.push_back({ 23, 9, 0 });
	level.m_keypads.push_back({ 13, 18, 1 });
	level.m_keypads.push_back({ 1, 9, 2 });

	//Killer
	level.m_killers.push_back({ 2, 2 });

	return level;
}

/// <summary>
/// The Layout for the second level.
/// </summary>
CStructLibrary::LevelLayout CLevelSelection::InitializeSecondLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 40;
	level.m_iHeight = 20;

	//Vaults
	level.m_vaults.push_back({ 7, 12, 7, 13, 7, 14 });

	level.m_vaults.push_back({ 17, 3, 18, 3, 19, 3 });
	level.m_walls.push_back({ 17, 2 });
	level.m_walls.push_back({ 17, 1 });

	//Pallets
	level.m_pallets.push_back({ 23, 8, 23, 9, 23, 10 });
	level.m_walls.push_back({ 22, 8 });
	level.m_walls.push_back({ 24, 8 });
	level.m_walls.push_back({ 22, 10 });
	level.m_walls.push_back({ 24, 10 });

	level.m_pallets.push_back({ 26, 15, 27, 15, 28, 15 });
	level.m_walls.push_back({ 25, 15 });
	level.m_walls.push_back({ 29, 15 });

	//Generators
	level.m_generators.push_back({ 32, 15 });
	level.m_generators.push_back({ 7, 3 });
	level.m_generators.push_back({ 27, 6 });

	//Doors
	level.m_doors.push_back({ 39, 6 });
	level.m_doors.push_back({ 0, 17 });

	//Keypads
	level.m_keypads.push_back({ 38, 5, 0 });
	level.m_keypads.push_back({ 1, 16, 1 });

	//Killer
	level.m_killers.push_back({ 2, 2 });

	return level;
}

/// <summary>
/// The Layout for the third level.
/// </summary>
CStructLibrary::LevelLayout CLevelSelection::InitializeThirdLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 25;
	level.m_iHeight = 20;

	//Vaults
	level.m_vaults.push_back({ 9, 16, 10, 16, 11, 16 });

	//Pallets
	level.m_pallets.push_back({ 11, 6, 11, 7, 11, 8 });

	//Generators
	level.m_generators.push_back({ 3, 7 });
	level.m_generators.push_back({ 11, 3 });
	level.m_generators.push_back({ 17, 7 });
	level.m_generators.push_back({ 16, 16 });
	level.m_generators.push_back({ 10, 13 });
	level.m_generators.push_back({ 4, 17 });

	//Doors
	level.m_doors.push_back({ 12, 19 });

	//Keypads
	level.m_keypads.push_back({ 13, 18, 0 });

	//Killer
	level.m_killers.push_back({ 2, 2 });

	return level;
}

/// <summary>
/// The Layout for the fourth level.
/// </summary>
CStructLibrary::LevelLayout CLevelSelection::InitializeFourthLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = 45;
	level.m_iHeight = 27;

	//Vaults
	level.m_vaults.push_back({ 3, 7, 3, 8, 3, 9 });
	level.m_vaults.push_back({ 1, 9 , 2, 9, 36, 9 });
	level.m_walls.push_back({ 3, 6 });
	level.m_walls.push_back({ 3, 5 });

	level.m_vaults.push_back({ 11, 23, 12, 23, 13, 23 });
	level.m_vaults.push_back({ 13, 24, 13, 25, 34, 19 });

	//Pallets
	level.m_pallets.push_back({ 36, 10, 36, 11, 36, 12 });
	level.m_walls.push_back({ 36, 13 });

	level.m_pallets.push_back({ 31, 19, 32, 19, 33, 19 });

	//Generators
	level.m_generators.push_back({ 10, 5 });
	level.m_generators.push_back({ 8, 23 });
	level.m_generators.push_back({ 20, 10 });
	level.m_generators.push_back({ 40, 7 });
	level.m_generators.push_back({ 37, 20 });

	//Doors
	level.m_doors.push_back({ 25, 0 });
	level.m_doors.push_back({ 20, 26 });

	//Keypads
	level.m_keypads.push_back({ 24, 1, 0 });
	level.m_keypads.push_back({ 21, 25, 1 });

	//Killer
	level.m_killers.push_back({ 2, 2 });
	level.m_killers.push_back({ 42, 24 });

	return level;
}


// Filestram opens .txt file with the level in it
// For(each) loop iterates over each character
// X and/or Y Coordinates increase for each iterations
// Switch for each character, depnding what character, you add a wall or whatever (level.m_Walls.push_back({ xs, y });)