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
	std::vector<Generator> m_Generators = {};

	//The Doors the player can escape through
	struct Door
	{
		int32_t m_iDoorPosX = 0;
		int32_t m_iDoorPosY = 0;
		bool m_bIsOpen = false;
	};
	std::vector<Door> m_Doors;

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
	std::vector<Vault> m_Vaults;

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
	std::vector<Pallet> m_Pallets;

	//The walls that act as obsticales
	struct Wall
	{
		int32_t m_iWallPosX = 0;
		int32_t m_iWallPosY = 0;
	};
	std::vector<Wall> m_Walls;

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
	std::vector<Keypad> m_Keypads;

	//The Killer that will hunt the player
	struct Killer
	{
		int32_t m_iKillerPosX = 0;
		int32_t m_iKillerPosY = 0;
		char m_cLastTile = ' ';
	};
	std::vector<Killer> m_Killers;

	struct LevelLayout 
	{
		int32_t m_iHeight = 0;
		int32_t m_iWidth = 0;
		
		std::vector<Generator> m_Generators;
		std::vector<Door> m_Doors;
		std::vector<Vault> m_Vaults;
		std::vector<Pallet> m_Pallets;
		std::vector<Wall> m_Walls;
		std::vector<Keypad> m_Keypads;
		std::vector<Killer> m_Killers;
	};
};

#endif // !STRUCTLIBRARY_H

