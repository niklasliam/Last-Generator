/*****************************************************************************
* Project: ConsoleProjectCpp
* File : LevelSelection.h
* Date : 25.09.2025
* Author : Niklas Mosbach
*
* This header is for initializing and managing all of the levels. The layout,
* for how each level has to specifically look like is saved here, 
* to later return that finished level. 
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

#ifndef LEVELSELECTION_H
#define LEVELSELECTION_H

#include <string>
#include "StructLibrary.h"
using namespace std;

#pragma once
class CLevelSelection
{
public:
	bool SelectLevel(CStructLibrary::LevelLayout& a_outLevel);
	CStructLibrary::LevelLayout InitializeFirstLevel();
	CStructLibrary::LevelLayout InitializeSecondLevel();
	CStructLibrary::LevelLayout InitializeThirdLevel();
	CStructLibrary::LevelLayout InitializeFourthLevel();

private:

	/// <summary>
	/// To catch the users input for the selection screen.
	/// </summary>
	char m_cSelectionInput = ' ';
	/// <summary>
	/// To check if the selection screen still needs to loop.
	/// </summary>
	bool m_bIsLooping = true;

	/// <summary>
	/// The text displays:
	/// </summary>
	const string M_S_SLCT_CMD = string("Select a Level");
	const string M_S_FRST_CMD = string("1. Landing Site (easy)");
	const string M_S_SCND_CMD = string("2. Hollow Fields (medium)");
	const string M_S_THRD_CMD = string("3. Forgotten Path (hard)");
	const string M_S_FRTH_CMD = string("4. The Labubu Burrow (very hard)");
	const string M_S_QUIT_CMD = string("\n\n" "Press 'q' to return to main menu");
	const string M_S_ERR_CMD = string("\n" "ERROR: ");
	const string M_S_NOCO_CMD = string(" was no correct command.");
	const string M_S_CLS_CMD = string("cls");
	const string M_S_CLEAR_CMD = string("clear");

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

	/// <summary>
	/// For the value 0.
	/// </summary>
	const static int32_t M_I_VALUE_ZERO = 0;
	/// <summary>
	/// For the value 1.
	/// </summary>
	const static int32_t M_I_VALUE_ONE = 1;
	/// <summary>
	/// For the value 2.
	/// </summary>
	const static int32_t M_I_VALUE_TWO = 2;
	/// <summary>
	/// For the value 3.
	/// </summary>
	const static int32_t M_I_VALUE_THREE = 3;
	/// <summary>
	/// For the value 4.
	/// </summary>
	const static int32_t M_I_VALUE_FOUR = 4;
	/// <summary>
	/// For the value 5.
	/// </summary>
	const static int32_t M_I_VALUE_FIVE = 5;
	/// <summary>
	/// For the value 6.
	/// </summary>
	const static int32_t M_I_VALUE_SIX = 6;
	/// <summary>
	/// For the value 7.
	/// </summary>
	const static int32_t M_I_VALUE_SEVEN = 7;
	/// <summary>
	/// For the value 8.
	/// </summary>
	const static int32_t M_I_VALUE_EIGHT = 8;
	/// <summary>
	/// For the value 9.
	/// </summary>
	const static int32_t M_I_VALUE_NINE = 9;
	/// <summary>
	/// For the value 10.
	/// </summary>
	const static int32_t M_I_VALUE_TEN = 10;
	/// <summary>
	/// For the value 11.
	/// </summary>
	const static int32_t M_I_VALUE_ELEVEN = 11;
	/// <summary>
	/// For the value 12.
	/// </summary>
	const static int32_t M_I_VALUE_TWELVE = 12;
	/// <summary>
	/// For the value 13.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTEEN = 13;
	/// <summary>
	/// For the value 14.
	/// </summary>
	const static int32_t M_I_VALUE_FOURTEEN = 14;
	/// <summary>
	/// For the value 15.
	/// </summary>
	const static int32_t M_I_VALUE_FIFTEEN = 15;
	/// <summary>
	/// For the value 16.
	/// </summary>
	const static int32_t M_I_VALUE_SIXTEEN = 16;
	/// <summary>
	/// For the value 17.
	/// </summary>
	const static int32_t M_I_VALUE_SEVENTEEN = 17;
	/// <summary>
	/// For the value 18.
	/// </summary>
	const static int32_t M_I_VALUE_EIGHTTEEN = 18;
	/// <summary>
	/// For the value 19.
	/// </summary>
	const static int32_t M_I_VALUE_NINETEEN = 19;
	/// <summary>
	/// For the value 20.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTY = 20;
	/// <summary>
	/// For the value 21.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYONE = 21;
	/// <summary>
	/// For the value 22.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYTWO = 22;
	/// <summary>
	/// For the value 23.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYTHREE = 23;
	/// <summary>
	/// For the value 24.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYFOUR = 24;
	/// <summary>
	/// For the value 25.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYFIVE = 25;
	/// <summary>
	/// For the value 26.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYSIX = 26;
	/// <summary>
	/// For the value 27.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYSEVEN = 27;
	/// <summary>
	/// For the value 28.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYEIGHT = 28;
	/// <summary>
	/// For the value 29.
	/// </summary>
	const static int32_t M_I_VALUE_TWENTYNINE = 29;
	/// <summary>
	/// For the value 31.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYONE = 31;
	/// <summary>
	/// For the value 32.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYTWO = 32;
	/// <summary>
	/// For the value 33.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYTHREE = 33;
	/// <summary>
	/// For the value 34.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYFOUR = 34;
	/// <summary>
	/// For the value 36.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYSIX = 36;
	/// <summary>
	/// For the value 37.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYSEVEN = 37;
	/// <summary>
	/// For the value 38.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYEIGHT = 38;
	/// <summary>
	/// For the value 39.
	/// </summary>
	const static int32_t M_I_VALUE_THIRTYNINE = 39;
	/// <summary>
	/// For the value 40.
	/// </summary>
	const static int32_t M_I_VALUE_FORTY = 40;
	/// <summary>
	/// For the value 42.
	/// </summary>
	const static int32_t M_I_VALUE_FORTYTWO = 42;
	/// <summary>
	/// For the value 45.
	/// </summary>
	const static int32_t M_I_VALUE_FORTYFIVE = 45;
};

#endif // !LEVELSELECTION_H

