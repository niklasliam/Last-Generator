#ifndef LEVELSELECTION_H
#define LEVELSELECTION_H

#include <string>
#include "StructLibrary.h"
using namespace std;

#pragma once
class CLevelSelection
{
public:
	bool SelectLevel(CStructLibrary::LevelLayout& outLevel);
	CStructLibrary::LevelLayout InitializeFirstLevel();
	CStructLibrary::LevelLayout InitializeSecondLevel();
	CStructLibrary::LevelLayout InitializeThirdLevel();
	CStructLibrary::LevelLayout InitializeFourthLevel();

private:
	char m_cSelectionInput = ' ';
	bool m_bIsLooping = true;

	const string M_S_SLCT_CMD = string("Select a Level");
	const string M_S_FRST_CMD = string("1. (easy)");
	const string M_S_SCND_CMD = string("2. (medium)");
	const string M_S_THRD_CMD = string("3. (hard)");
	const string M_S_FRTH_CMD = string("4. (very hard)");
	const string M_S_ERR_CMD = string("ERROR: ");
	const string M_S_NOCO_CMD = string(" was no correct command.");


	/// <summary>
	/// Enum for the input options of the selection menu.
	/// </summary>
	enum class E_SELECTION_COMMAND : char
	{
		SC_FIRST = '1',
		SC_SECOND = '2',
		SC_THIRD = '3',
		SC_FOURTH = '4',
		SC_QUIT = 'q'
	};
};

#endif // !LEVELSELECTION_H

