#include "MyProjectGameMode.h"
#include "MyProjectPlayerController.h"
#include "MyProjectHUD.h"

AMyProjectGameMode::AMyProjectGameMode()
{
	PlayerControllerClass = AMyProjectPlayerController::StaticClass();
	HUDClass = AMyProjectHUD::StaticClass();
	DefaultPawnClass = nullptr;
}
