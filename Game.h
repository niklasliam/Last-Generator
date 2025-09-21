#ifndef GAME_H
#define GAME_H

#pragma once
#include <string>
#include <vector>
#include <conio.h>
using namespace std;

class CGame
{
public:
	struct Node {int x, y;};
	void InitializeRoom(void);
	void GameLoop(void);
	Node HuntPlayer(void);

private:
	static const int m_iRoomX = 20;
	static const int m_iRoomY = 20;
	char m_Room[m_iRoomY][m_iRoomX];
	int m_iPlayerX = 0;
	int m_iPlayerY = 0;
	bool m_bIsLooping = false;
	char m_cPlayerInput = ' ';
	int m_iFinishedGens = 0;
	bool m_bUnlockedKeypads = false;
	bool m_bPlayerMoved = false;

	//Enum for the controls of the player 
	enum class E_GAME_COMMAND : char
	{
		Up = 'w',
		Down = 's',
		Left = 'a',
		Right = 'd',
		Quit = 'q',
		Interact = ' '
	};

	//The Generators that need to be repaired
	struct Generator 
	{
	public:
		int m_iGenPosX = 0;
		int m_iGenPosY = 0;
		int m_iGenProg = 0;
		int m_iGenFin = 5;
		bool m_bIsGenDone = false;
	};
	std::vector<Generator> m_Generators;

	//The Doors the player can escape through
	struct Door 
	{
	public: 
		int m_iDoorPosX = 0;
		int m_iDoorPosY = 0;
		bool m_bIsOpen = false;
	};
	std::vector<Door> m_Doors;

	//Vaults that can be vaulted
	struct Vault
	{
	public:
		int m_iVaultPosUpX = 0;
		int m_iVaultPosUpY = 0;
		int m_iVaultPosMidX = 0;
		int m_iVaultPosMidY = 0;
		int m_iVaultPosDownX = 0;
		int m_iVaultPosDownY = 0;
	};
	std::vector<Vault> m_Vaults;

	//The pallets wich can be dropped and then transform into vaults
	struct Pallet 
	{
	public:
		int m_iPalletPosUpX = 0;
		int m_iPalletPosUpY = 0;
		int m_iPalletPosMidX = 0;
		int m_iPalletPosMidY = 0;
		int m_iPalletPosDownX = 0;
		int m_iPalletPosDownY = 0;
		bool m_bWasDrooped = false;
	};
	std::vector<Pallet> m_Pallets;

	//The Keypad the player needs to interact with to open the door
	struct Keypad 
	{
	public:
		int m_iKeyPosX = 0;
		int m_iKeyPosY = 0;
		int m_iKeyIndex = 0;
		int m_iKeyProg = 0;
		int m_iKeyFin = 3;
		bool m_bIsKeyDone = false;
	};
	std::vector<Keypad> m_Keypads;

	//The Killer that will hunt the player
	struct Killer 
	{
		int m_iKillerPosX = 0;
		int m_iKillerPosY = 0;
	};
	Killer m_Killer;
};

#endif 

