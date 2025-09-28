#ifndef MAPS_H
#define MAPS_H

#pragma once
class CMaps
{
public:
	void DisplayMapSelection(void);
	void ChooseMap(void);

private:
	bool m_bIsLooping = false;
	char m_cMapInput = ' ';
	char m_cCheckInput = ' ';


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

