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
	const char m_test = '\u0128';
	static const int m_iRoomX = 20;
	static const int m_iRoomY = 20;
	char m_Room[m_iRoomY][m_iRoomX];
	int m_iPlayerX;
	int m_iPlayerY;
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
		int m_iGenPosX;
		int m_iGenPosY;
		int m_iGenProg = 0;
		int m_iGenFin = 5;
		bool m_bIsGenDone = false;
	};
	std::vector<Generator> m_Generators;

	//The Doors the player can escape through
	struct Door 
	{
	public: 
		int m_iDoorPosX;
		int m_iDoorPosY;
		bool m_bIsOpen = false;
	};
	std::vector<Door> m_Doors;

	//The pallets wich can be dropped
	struct Pallet 
	{
	public:
		int m_iPalletPosUpX;
		int m_iPalletPosUpY;
		int m_iPalletPosMidX;
		int m_iPalletPosMidY;
		int m_iPalletPosDownX;
		int m_iPalletPosDownY;
		bool m_bWasDrooped = false;
	};
	std::vector<Pallet> m_Pallets;

	//The Keypad the player needs to interact with to open the door
	struct Keypad 
	{
	public:
		int m_iKeyPosX;
		int m_iKeyPosY;
		int m_iKeyIndex;
		int m_iKeyProg = 0;
		int m_iKeyFin = 3;
		bool m_bIsKeyDone = false;
	};
	std::vector<Keypad> m_Keypads;

	//The Killer that will hunt the player
	struct Killer 
	{
		int m_iKillerPosX;
		int m_iKillerPosY;
	};
	Killer m_Killer;
};

#endif 

