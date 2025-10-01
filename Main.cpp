
#include <iostream>
#include "Engine.h"

/// <summary>
/// The main application and heart of the game, that is responsible
/// for initializing looping and ending the application accordingly.
/// </summary>
/// <returns>The error code of the Projec. 0 if no error occured.</returns>
int main()
{
	CEngine* pEngine = nullptr;

	if (pEngine == nullptr) pEngine = new CEngine();

	if (pEngine != nullptr) pEngine->Initialize();
	while (pEngine != nullptr && pEngine->GetRun())
	{
		pEngine->Run();
	}
	if (pEngine != nullptr) pEngine->Finalize();
	
	if (pEngine != nullptr)
	{
		delete pEngine;
		pEngine = nullptr;
	}
}
