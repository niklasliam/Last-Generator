#include "Maps.h"
#include <iostream>
#include <conio.h>
#include "LevelSelection.h"

/// <summary>
/// Will print out the selecatble map 
/// options for the player to chose from.
/// </summary>
void CMaps::DisplayMapSelection(void)
{
	std::cout << M_S_SLCT_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_FRST_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_SCND_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_THRD_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_FRTH_CMD << std::endl;
	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << M_S_QUIT_CMD << std::endl;

	m_bIsLooping = true;
	ChooseMap();
}

/// <summary>
/// To catch the input for the 
/// map the player choses to see. 
/// </summary>
void CMaps::ChooseMap(void)
{
	while (m_bIsLooping)
	{
		m_cMapInput = _getch();

		switch (static_cast<E_MAP_COMMAND>(m_cMapInput))
		{
		case E_MAP_COMMAND::MC_FIRST:
		{
			FirstMap();
			break;
		}
		case E_MAP_COMMAND::MC_SECOND:
		{
			SecondMap();
			break;
		}

		case E_MAP_COMMAND::MC_THIRD:
		{
			ThirdMap();
			break;
		}

		case E_MAP_COMMAND::MC_FOURTH:
		{
			FourthMap();
			break;
		}

		case E_MAP_COMMAND::MC_QUIT:
			m_bIsLooping = false;
			break;

		default:
			DisplayDefaultText();
			break;
		}
	}
}

/// <summary>
/// Creates and displays the first level
/// for the player to observe.
/// </summary>
void CMaps::FirstMap(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	m_iRoomX = M_I_VALUE_TWENTYFIVE;
	m_iRoomY = M_I_VALUE_TWENTY;

	//Take the data for the level from the LevelSelection class
	CLevelSelection* pLevelSelection = nullptr;
	if (pLevelSelection == nullptr) pLevelSelection = new CLevelSelection();

	if (pLevelSelection != nullptr)
	{
		//To get the level data (layout, etc.)
		CStructLibrary::LevelLayout level = pLevelSelection->InitializeFirstLevel();
		DisplayLevel(level);

		delete pLevelSelection;
		pLevelSelection = nullptr;
	}
	m_cCheckInput = _getch();
	if (m_cCheckInput == M_C_RTRN_CMD)
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#else
		system(M_S_CLEAR_CMD);
#endif
		DisplayMapSelection();
	}
	else m_bIsLooping = false;

}

/// <summary>
/// Creates and displays the second level
/// for the player to observe.
/// </summary>
void CMaps::SecondMap(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	m_iRoomX = M_I_VALUE_FOURTY;
	m_iRoomY = M_I_VALUE_TWENTY;

	CLevelSelection* pLevelSelection = nullptr;
	if (pLevelSelection == nullptr) pLevelSelection = new CLevelSelection();
	if (pLevelSelection != nullptr)
	{
		CStructLibrary::LevelLayout level = pLevelSelection->InitializeSecondLevel();
		DisplayLevel(level);

		delete pLevelSelection;
		pLevelSelection = nullptr;
	}


	m_cCheckInput = _getch();
	if (m_cCheckInput == M_C_RTRN_CMD)
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#else
		system(M_S_CLEAR_CMD);
#endif
		DisplayMapSelection();
	}
	else m_bIsLooping = false;
}

/// <summary>
/// Creates and displays the third level
/// for the player to observe.
/// </summary>
void CMaps::ThirdMap(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif

	m_iRoomX = M_I_VALUE_TWENTYFIVE;
	m_iRoomY = M_I_VALUE_TWENTY;

	CLevelSelection* pLevelSelection = nullptr;
	if (pLevelSelection == nullptr) pLevelSelection = new CLevelSelection();
	if (pLevelSelection != nullptr)
	{
		CStructLibrary::LevelLayout level = pLevelSelection->InitializeThirdLevel();
		DisplayLevel(level);

		delete pLevelSelection;
		pLevelSelection = nullptr;
	}

	m_cCheckInput = _getch();
	if (m_cCheckInput == M_C_RTRN_CMD)
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#else
		system(M_S_CLEAR_CMD);
#endif
		DisplayMapSelection();
	}
	else m_bIsLooping = false;

}

/// <summary>
/// Creates and displays the fourth level
/// for the player to observe.
/// </summary>
void CMaps::FourthMap(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif

	m_iRoomX = M_I_VALUE_FOURTYFIVE;
	m_iRoomY = M_I_VALUE_TWENTYSEVEN;

	CLevelSelection* pLevelSelection = nullptr;
	if (pLevelSelection == nullptr) pLevelSelection = new CLevelSelection();
	if (pLevelSelection != nullptr)
	{
		CStructLibrary::LevelLayout level = pLevelSelection->InitializeFourthLevel();
		DisplayLevel(level);

		delete pLevelSelection;
		pLevelSelection = nullptr;
	}

	m_cCheckInput = _getch();
	if (m_cCheckInput == M_C_RTRN_CMD)
	{
#ifdef _WIN32
		system(M_S_CLS_CMD.c_str());
#else
		system(M_S_CLEAR_CMD);
#endif
		DisplayMapSelection();
	}
	else m_bIsLooping = false;
}

/// <summary>
/// The default text that will be displayed,
/// when the user enters invalid input.
/// </summary>
void CMaps::DisplayDefaultText(void)
{
#ifdef _WIN32
	system(M_S_CLS_CMD.c_str());
#else
	system(M_S_CLEAR_CMD);
#endif
	std::cout << M_S_SLCT_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_FRST_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_SCND_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_THRD_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_FRTH_CMD << std::endl;
	std::cout << std::endl;
	std::cout << M_S_QUIT_CMD << std::endl;
	std::cout << M_S_ERRR_CMD << m_cMapInput << M_S_NVLD_CMD << std::endl;
}

/// <summary>
/// To display the level, by using the 
/// Struct Library with it's level layout. 
/// </summary>
void CMaps::DisplayLevel(const CStructLibrary::LevelLayout& a_level)
{
	m_iRoomX = a_level.m_iWidth;
	m_iRoomY = a_level.m_iHeight;

	m_iPlayerX = m_iRoomX / M_I_VALUE_TWO;
	m_iPlayerY = m_iRoomY / M_I_VALUE_TWO;

	m_cRoom = std::vector<std::vector<char>>(m_iRoomY, std::vector<char>(m_iRoomX, M_C_EMPT_CMD));

	for (int y = M_I_VALUE_ZERO; y < m_iRoomY; ++y)
	{
		for (int x = M_I_VALUE_ZERO; x < m_iRoomX; ++x)
		{
			if (y == M_I_VALUE_ZERO || y == m_iRoomY - M_I_VALUE_ONE || x == M_I_VALUE_ZERO || x == m_iRoomX - M_I_VALUE_ONE)
			{
				m_cRoom[y][x] = M_C_OWLL_CMD;
			}
		}
	}

	//Fill in the specific components
	ComponentCreation(a_level);

	//Repaint the tiles
	Repaint();

	std::cout << M_S_PRSS_CMD << std::endl;
	std::cout << M_S_MNMN_CMD << std::endl;
}

/// <summary>
/// To define each necessary component of the level,
/// that needs to be displayed as well.
/// </summary>
void CMaps::ComponentCreation(const CStructLibrary::LevelLayout& a_level)
{
	//Killer
	for (auto& killer : a_level.m_killers)
		m_cRoom[killer.m_iKillerPosY][killer.m_iKillerPosX] = M_C_KLLR_CMD;

	//Generators
	for (auto& gen : a_level.m_generators)
		m_cRoom[gen.m_iGenPosY][gen.m_iGenPosX] = M_C_GNS_CMD;

	//Doors
	for (auto& door : a_level.m_doors)
		m_cRoom[door.m_iDoorPosY][door.m_iDoorPosX] = M_C_DRS_CMD;

	//Keypads
	for (auto& key : a_level.m_keypads)
		m_cRoom[key.m_iKeyPosY][key.m_iKeyPosX] = M_C_LVR_CMD;

	//Walls
	for (auto& wall : a_level.m_walls)
		m_cRoom[wall.m_iWallPosY][wall.m_iWallPosX] = M_C_VLTW_CMD;

	//Pallets 
	for (auto& pallet : a_level.m_pallets)
	{
		m_cRoom[pallet.m_iPalletPosUpY][pallet.m_iPalletPosUpX] = M_C_VLTW_CMD;
		m_cRoom[pallet.m_iPalletPosMidY][pallet.m_iPalletPosMidX] = M_C_VLT_CMD;
		m_cRoom[pallet.m_iPalletPosDownY][pallet.m_iPalletPosDownX] = M_C_VLTW_CMD;
	}

	//Vaults 
	for (auto& vault : a_level.m_vaults)
	{
		m_cRoom[vault.m_iVaultPosUpY][vault.m_iVaultPosUpX] = M_C_VLTW_CMD;
		m_cRoom[vault.m_iVaultPosMidY][vault.m_iVaultPosMidX] = M_C_PLLT_CMD;
		m_cRoom[vault.m_iVaultPosDownY][vault.m_iVaultPosDownX] = M_C_VLTW_CMD;
	}

	//Player
	m_cRoom[m_iPlayerY][m_iPlayerX] = M_C_PLR_CMD;
}

/// <summary>
/// To give the normal looking letters
/// their own game design repaint.
/// </summary>
void CMaps::Repaint(void)
{
	for (int y = M_I_VALUE_ZERO; y < m_iRoomY; ++y)
	{
		for (int x = M_I_VALUE_ZERO; x < m_iRoomX; ++x)
		{
			m_cTile = m_cRoom[y][x];
			if (m_cTile == M_C_OWLL_CMD) std::cout << M_S_SOWLL_CMD;
			else if (m_cTile == M_C_DRS_CMD) std::cout << M_S_SDRS_CMD;
			else if (m_cTile == M_C_PLR_CMD) std::cout << M_S_SPLR_CMD;
			else if (m_cTile == M_C_VLTW_CMD) std::cout << M_S_SVLTW_CMD;
			else if (m_cTile == M_C_PLLT_CMD) std::cout << M_S_SPLLT_CMD;
			else if (m_cTile == M_C_VLT_CMD) std::cout << M_S_SVLT_CMD;
			else if (m_cTile == M_C_LVR_CMD) std::cout << M_S_SLVR_CMD;
			else if (m_cTile == M_C_GNS_CMD) std::cout << M_S_SGNS_CMD;
			else if (m_cTile == M_C_KLLR_CMD) std::cout << M_S_SKLLR_CMD;
			else std::cout << m_cTile;
		}
		std::cout << std::endl;
	}
}


