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
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif

	//Available Maps
	std::cout << M_S_SLCT_CMD << std::endl;
	std::cout << M_S_FRST_CMD << std::endl;
	std::cout << M_S_SCND_CMD << std::endl;
	std::cout << M_S_THRD_CMD << std::endl;
	std::cout << M_S_FRTH_CMD << std::endl;
	std::cout << M_S_QUIT_CMD;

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
			system(M_S_CLS_CMD.c_str());
#else
			system(M_S_CLEAR_CMD);
#endif
			//Text will be displayed again, with fitting error message
			std::cout << M_S_SLCT_CMD << std::endl;
			std::cout << M_S_FRST_CMD << std::endl;
			std::cout << M_S_SCND_CMD << std::endl;
			std::cout << M_S_THRD_CMD << std::endl;
			std::cout << M_S_FRTH_CMD << std::endl;
			std::cout << M_S_QUIT_CMD;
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
	level.m_iWidth = M_I_VALUE_TWENTYFIVE;
	level.m_iHeight = M_I_VALUE_TWENTY;

	//Vaults
	level.m_vaults.push_back({ M_I_VALUE_NINETEEN, M_I_VALUE_ELEVEN, 
	M_I_VALUE_NINETEEN, M_I_VALUE_TWELVE, M_I_VALUE_NINETEEN, M_I_VALUE_THIRTEEN });
	level.m_walls.push_back({ M_I_VALUE_EIGHTTEEN, M_I_VALUE_ELEVEN });
	level.m_walls.push_back({ M_I_VALUE_TWENTY, M_I_VALUE_THIRTEEN });

	level.m_vaults.push_back({ M_I_VALUE_SEVEN, M_I_VALUE_SIXTEEN, 
	M_I_VALUE_EIGHT, M_I_VALUE_SIXTEEN, M_I_VALUE_NINE, M_I_VALUE_SIXTEEN });
	level.m_walls.push_back({ M_I_VALUE_TEN, M_I_VALUE_SIXTEEN });


	//Pallets
	level.m_pallets.push_back({ M_I_VALUE_TWELVE, M_I_VALUE_THREE, 
	M_I_VALUE_TWELVE, M_I_VALUE_FOUR, M_I_VALUE_TWELVE, M_I_VALUE_FIVE });
	level.m_walls.push_back({ M_I_VALUE_TWELVE, M_I_VALUE_TWO });
	level.m_walls.push_back({ M_I_VALUE_TWELVE, M_I_VALUE_ONE });

	//Generators
	level.m_generators.push_back({ M_I_VALUE_SEVENTEEN, M_I_VALUE_FOUR });
	level.m_generators.push_back({ M_I_VALUE_FOUR, M_I_VALUE_FIFTEEN });

	//Doors
	level.m_doors.push_back({ M_I_VALUE_TWENTYFOUR, M_I_VALUE_TEN });
	level.m_doors.push_back({ M_I_VALUE_TWELVE, M_I_VALUE_NINETEEN });
	level.m_doors.push_back({ M_I_VALUE_ZERO, M_I_VALUE_TEN });

	//Keypads
	level.m_keypads.push_back({ M_I_VALUE_TWENTYTHREE, M_I_VALUE_NINE, M_I_VALUE_ZERO });
	level.m_keypads.push_back({ M_I_VALUE_THIRTEEN, M_I_VALUE_EIGHTTEEN, M_I_VALUE_ONE });
	level.m_keypads.push_back({ M_I_VALUE_ONE, M_I_VALUE_NINE, M_I_VALUE_TWO });

	//Killer
	level.m_killers.push_back({ M_I_VALUE_TWO, M_I_VALUE_TWO });

	return level;
}

/// <summary>
/// The Layout for the second level.
/// </summary>
CStructLibrary::LevelLayout CLevelSelection::InitializeSecondLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = M_I_VALUE_FORTY;
	level.m_iHeight = M_I_VALUE_TWENTY;

	//Vaults
	level.m_vaults.push_back({ M_I_VALUE_SEVEN, M_I_VALUE_TWELVE,
	M_I_VALUE_SEVEN, M_I_VALUE_THIRTEEN, M_I_VALUE_SEVEN, M_I_VALUE_FOURTEEN });

	level.m_vaults.push_back({ M_I_VALUE_SEVENTEEN, M_I_VALUE_THREE, 
	M_I_VALUE_EIGHTTEEN, M_I_VALUE_THREE, M_I_VALUE_NINETEEN, M_I_VALUE_THREE });
	level.m_walls.push_back({ M_I_VALUE_SEVENTEEN, M_I_VALUE_TWO });
	level.m_walls.push_back({ M_I_VALUE_SEVENTEEN, M_I_VALUE_ONE });

	//Pallets
	level.m_pallets.push_back({ M_I_VALUE_TWENTYTHREE, M_I_VALUE_EIGHT, 
	M_I_VALUE_TWENTYTHREE, M_I_VALUE_NINE, M_I_VALUE_TWENTYTHREE, M_I_VALUE_TEN });
	level.m_walls.push_back({ M_I_VALUE_TWENTYTWO, M_I_VALUE_EIGHT });
	level.m_walls.push_back({ M_I_VALUE_TWENTYFOUR, M_I_VALUE_EIGHT });
	level.m_walls.push_back({ M_I_VALUE_TWENTYTWO, M_I_VALUE_TEN });
	level.m_walls.push_back({ M_I_VALUE_TWENTYFOUR, M_I_VALUE_TEN });

	level.m_pallets.push_back({ M_I_VALUE_TWENTYSIX, M_I_VALUE_FIFTEEN, 
	M_I_VALUE_TWENTYSEVEN, M_I_VALUE_FIFTEEN, M_I_VALUE_TWENTYEIGHT, M_I_VALUE_FIFTEEN });
	level.m_walls.push_back({ M_I_VALUE_TWENTYFIVE, M_I_VALUE_FIFTEEN });
	level.m_walls.push_back({ M_I_VALUE_TWENTYNINE, M_I_VALUE_FIFTEEN });

	//Generators
	level.m_generators.push_back({ M_I_VALUE_THIRTYTWO, M_I_VALUE_FIFTEEN });
	level.m_generators.push_back({ M_I_VALUE_SEVEN, M_I_VALUE_THREE });
	level.m_generators.push_back({ M_I_VALUE_TWENTYSEVEN, M_I_VALUE_SIX });

	//Doors
	level.m_doors.push_back({ M_I_VALUE_THIRTYNINE, M_I_VALUE_SIX });
	level.m_doors.push_back({ M_I_VALUE_ZERO, M_I_VALUE_SEVENTEEN });

	//Keypads
	level.m_keypads.push_back({ M_I_VALUE_THIRTYEIGHT, M_I_VALUE_FIVE, M_I_VALUE_ZERO });
	level.m_keypads.push_back({ M_I_VALUE_ONE, M_I_VALUE_SIXTEEN, M_I_VALUE_ONE });

	//Killer
	level.m_killers.push_back({ M_I_VALUE_TWO, M_I_VALUE_TWO });

	return level;
}

/// <summary>
/// The Layout for the third level.
/// </summary>
CStructLibrary::LevelLayout CLevelSelection::InitializeThirdLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = M_I_VALUE_TWENTYFIVE;
	level.m_iHeight = M_I_VALUE_TWENTY;

	//Vaults
	level.m_vaults.push_back({ M_I_VALUE_NINE, M_I_VALUE_SIXTEEN,
	M_I_VALUE_TEN, M_I_VALUE_SIXTEEN, M_I_VALUE_ELEVEN, M_I_VALUE_SIXTEEN });

	//Pallets
	level.m_pallets.push_back({ M_I_VALUE_ELEVEN, M_I_VALUE_SIX, 
	M_I_VALUE_ELEVEN, M_I_VALUE_SEVEN, M_I_VALUE_ELEVEN, M_I_VALUE_EIGHT });

	//Generators
	level.m_generators.push_back({ M_I_VALUE_THREE, M_I_VALUE_SEVEN });
	level.m_generators.push_back({ M_I_VALUE_ELEVEN, M_I_VALUE_THREE });
	level.m_generators.push_back({ M_I_VALUE_SEVENTEEN, M_I_VALUE_SEVEN });
	level.m_generators.push_back({ M_I_VALUE_SIXTEEN, M_I_VALUE_SIXTEEN });
	level.m_generators.push_back({ M_I_VALUE_TEN, M_I_VALUE_THIRTEEN });
	level.m_generators.push_back({ M_I_VALUE_FOUR, M_I_VALUE_SEVENTEEN });

	//Doors
	level.m_doors.push_back({ M_I_VALUE_TWELVE, M_I_VALUE_NINETEEN });

	//Keypads
	level.m_keypads.push_back({ M_I_VALUE_THIRTEEN, M_I_VALUE_EIGHTTEEN, M_I_VALUE_ZERO });

	//Killer
	level.m_killers.push_back({ M_I_VALUE_TWO, M_I_VALUE_TWO });

	return level;
}

/// <summary>
/// The Layout for the fourth level.
/// </summary>
CStructLibrary::LevelLayout CLevelSelection::InitializeFourthLevel()
{
	CStructLibrary::LevelLayout level;
	level.m_iWidth = M_I_VALUE_FORTYFIVE;
	level.m_iHeight = M_I_VALUE_TWENTYSEVEN;

	//Vaults
	level.m_vaults.push_back({ M_I_VALUE_THREE, M_I_VALUE_SEVEN, M_I_VALUE_THREE, M_I_VALUE_EIGHT, M_I_VALUE_THREE, M_I_VALUE_NINE });
	level.m_vaults.push_back({ M_I_VALUE_ONE, M_I_VALUE_NINE, M_I_VALUE_TWO, M_I_VALUE_NINE, M_I_VALUE_THIRTYSIX, M_I_VALUE_NINE });
	level.m_walls.push_back({ M_I_VALUE_THREE, M_I_VALUE_SIX });
	level.m_walls.push_back({ M_I_VALUE_THREE, M_I_VALUE_FIVE });

	level.m_vaults.push_back({ M_I_VALUE_ELEVEN, M_I_VALUE_TWENTYTHREE, 
	M_I_VALUE_TWELVE, M_I_VALUE_TWENTYTHREE, M_I_VALUE_THIRTEEN, M_I_VALUE_TWENTYTHREE });
	level.m_vaults.push_back({ M_I_VALUE_THIRTEEN, M_I_VALUE_TWENTYFOUR, M_I_VALUE_THIRTEEN, 
	M_I_VALUE_TWENTYFIVE, M_I_VALUE_THIRTYFOUR, M_I_VALUE_NINETEEN });

	//Pallets
	level.m_pallets.push_back({ M_I_VALUE_THIRTYSIX, M_I_VALUE_TEN, M_I_VALUE_THIRTYSIX, 
	M_I_VALUE_ELEVEN, M_I_VALUE_THIRTYSIX, M_I_VALUE_TWELVE });
	level.m_walls.push_back({ M_I_VALUE_THIRTYSIX, M_I_VALUE_THIRTEEN });

	level.m_pallets.push_back({ M_I_VALUE_THIRTYONE, M_I_VALUE_NINETEEN, M_I_VALUE_THIRTYTWO, 
	M_I_VALUE_NINETEEN, M_I_VALUE_THIRTYTHREE, M_I_VALUE_NINETEEN });

	//Generators
	level.m_generators.push_back({ M_I_VALUE_TEN, M_I_VALUE_FIVE });
	level.m_generators.push_back({ M_I_VALUE_EIGHT, M_I_VALUE_TWENTYTHREE });
	level.m_generators.push_back({ M_I_VALUE_TWENTY, M_I_VALUE_TEN });
	level.m_generators.push_back({ M_I_VALUE_FORTY, M_I_VALUE_SEVEN });
	level.m_generators.push_back({ M_I_VALUE_THIRTYSEVEN, M_I_VALUE_TWENTY });

	//Doors
	level.m_doors.push_back({ M_I_VALUE_TWENTYFIVE, M_I_VALUE_ZERO });
	level.m_doors.push_back({ M_I_VALUE_TWENTY, M_I_VALUE_TWENTYSIX });

	//Keypads
	level.m_keypads.push_back({ M_I_VALUE_TWENTYFOUR, M_I_VALUE_ONE, M_I_VALUE_ZERO });
	level.m_keypads.push_back({ M_I_VALUE_TWENTYONE, M_I_VALUE_TWENTYFIVE, M_I_VALUE_ONE });

	//Killer
	level.m_killers.push_back({ M_I_VALUE_TWO, M_I_VALUE_TWO });
	level.m_killers.push_back({ M_I_VALUE_FORTYTWO, M_I_VALUE_TWENTYFOUR });

	return level;
}