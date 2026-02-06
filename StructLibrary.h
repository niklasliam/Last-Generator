/*****************************************************************************
* Project: ConsoleProjectCpp
* File : StructLibrary.h
* Date : 25.09.2025
* Author : Niklas Mosbach
*
* This header provides the struct definitons for the game objects.
*
* These coded instructions, statements, and computer programs contain
* proprietary information of the author and are protected by Federal
* copyright law. They may not be disclosed to third parties or copied
* or duplicated in any form, in whole or in part, without the prior
* written consent of the author.
*
* History:
* 25.09.2025 NM Created
******************************************************************************/

#ifndef STRUCTLIBRARY_H
#define STRUCTLIBRARY_H

#include <vector>
#include<cstdint>

#pragma once
class CStructLibrary
{
public:

	/// <summary>
	/// The Generators that need to be repaired.
	/// </summary>
	struct Generator
	{
		int32_t m_iGenPosX = 0;
		int32_t m_iGenPosY = 0;
		int32_t m_iGenProg = 0;
		int32_t m_iGenFin = 5;
		bool m_bIsGenDone = false;
	};

	/// <summary>
	/// The Doors the player can escape through.
	/// </summary>
	struct Door
	{
		int32_t m_iDoorPosX = 0;
		int32_t m_iDoorPosY = 0;
		bool m_bIsOpen = false;
	};

	/// <summary>
	/// Vaults that can be vaulted.
	/// </summary>
	struct Vault
	{
		int32_t m_iVaultPosUpX = 0;
		int32_t m_iVaultPosUpY = 0;
		int32_t m_iVaultPosMidX = 0;
		int32_t m_iVaultPosMidY = 0;
		int32_t m_iVaultPosDownX = 0;
		int32_t m_iVaultPosDownY = 0;
	};

	/// <summary>
	/// The pallets wich can be dropped and then transform into vaults.
	/// </summary>
	struct Pallet
	{
		int32_t m_iPalletPosUpX = 0;
		int32_t m_iPalletPosUpY = 0;
		int32_t m_iPalletPosMidX = 0;
		int32_t m_iPalletPosMidY = 0;
		int32_t m_iPalletPosDownX = 0;
		int32_t m_iPalletPosDownY = 0;
		bool m_bWasDrooped = false;
	};

	/// <summary>
	/// The walls that act as obsticales.
	/// </summary>
	struct Wall
	{
		int32_t m_iWallPosX = 0;
		int32_t m_iWallPosY = 0;
	};

	/// <summary>
	/// The keypad the player needs to interact with to open the door.
	/// </summary>
	struct Keypad
	{
		int32_t m_iKeyPosX = 0;
		int32_t m_iKeyPosY = 0;
		int32_t m_iKeyIndex = 0;
		int32_t m_iKeyProg = 0;
		int32_t m_iKeyFin = 3;
		bool m_bIsKeyDone = false;
	};

	/// <summary>
	/// The Killer that will hunt the player.
	/// </summary>
	struct Killer
	{
		int32_t m_iKillerPosX = 0;
		int32_t m_iKillerPosY = 0;
		char m_cLastTile = ' ';
	};

	/// <summary>
	/// The layout "blueprint" for the levels.
	/// </summary>
	struct LevelLayout 
	{
		int32_t m_iHeight = 0;
		int32_t m_iWidth = 0;
		
		std::vector<Generator> m_generators;
		std::vector<Door> m_doors;
		std::vector<Vault> m_vaults;
		std::vector<Pallet> m_pallets;
		std::vector<Wall> m_walls;
		std::vector<Keypad> m_keypads;
		std::vector<Killer> m_killers;
	};
};

#endif // !STRUCTLIBRARY_H

