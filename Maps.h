#ifndef MAPS_H
#define MAPS_H

#include<vector>

#pragma once
class CMaps
{
public:
	void DisplayMapSelection(void);
	void ChooseMap(void);
	void DisplayFirstMap(void);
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
		MC_None = 0,
		MC_First = '1',
		MC_Second = '2',
		MC_Third = '3',
		MC_Fourth = '4',
		MC_Quit = '5',
		MC_Count
	};
};

#endif // !MAPS_H

