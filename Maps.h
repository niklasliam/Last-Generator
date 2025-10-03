#ifndef MAPS_H
#define MAPS_H

#include<vector>
#include"StructLibrary.h"

#pragma once
class CMaps
{
public:
	void DisplayMapSelection(void);
	void ChooseMap(void);
	void DisplayLevel(const CStructLibrary::LevelLayout& level);
	void DisplaySecondMap(void);
	void DisplayThirdMap(void);
	void DisplayFourthMap(void);

private:
	bool m_bIsLooping = false;
	char m_cMapInput = ' ';
	char m_cCheckInput = ' ';
	int32_t m_iRoomX = 0;
	int32_t m_iRoomY = 0;
	std::vector<std::vector<char>> m_Room;


	/// <summary>
	/// Enum for the input options of the map selection menu.
	/// </summary>
	enum class E_MAP_COMMAND : char
	{
		MC_FIRST = '1',
		MC_SECOND = '2',
		MC_THIRD = '3',
		MC_FOURTH = '4',
		MC_QUIT = '5'
	};
};

#endif // !MAPS_H

