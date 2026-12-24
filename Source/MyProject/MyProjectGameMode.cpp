#include "MyProjectGameMode.h"
#include "MyProjectPlayerController.h"

AMyProjectGameMode::AMyProjectGameMode()
{
	PlayerControllerClass = AMyProjectPlayerController::StaticClass();
	DefaultPawnClass = nullptr;
}
