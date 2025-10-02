#ifndef STRUCTLIBRARY_H
#define STRUCTLIBRARY_H

#include <vector>
#include<cstdint>

#pragma once
class CStructLibrary
{
public:
	//The Generators that need to be repaired
	struct Generator
	{
		int32_t m_iGenPosX = 0;
		int32_t m_iGenPosY = 0;
		int32_t m_iGenProg = 0;
		int32_t m_iGenFin = 5;
		bool m_bIsGenDone = false;
	};

	//The Doors the player can escape through
	struct Door
	{
		int32_t m_iDoorPosX = 0;
		int32_t m_iDoorPosY = 0;
		bool m_bIsOpen = false;
	};

	//Vaults that can be vaulted
	struct Vault
	{
		int32_t m_iVaultPosUpX = 0;
		int32_t m_iVaultPosUpY = 0;
		int32_t m_iVaultPosMidX = 0;
		int32_t m_iVaultPosMidY = 0;
		int32_t m_iVaultPosDownX = 0;
		int32_t m_iVaultPosDownY = 0;
	};

	//The pallets wich can be dropped and then transform into vaults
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

	//The walls that act as obsticales
	struct Wall
	{
		int32_t m_iWallPosX = 0;
		int32_t m_iWallPosY = 0;
	};

	//The keypad the player needs to interact with to open the door
	struct Keypad
	{
		int32_t m_iKeyPosX = 0;
		int32_t m_iKeyPosY = 0;
		int32_t m_iKeyIndex = 0;
		int32_t m_iKeyProg = 0;
		int32_t m_iKeyFin = 3;
		bool m_bIsKeyDone = false;
	};

	//The Killer that will hunt the player
	struct Killer
	{
		int32_t m_iKillerPosX = 0;
		int32_t m_iKillerPosY = 0;
		char m_cLastTile = ' ';
	};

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

