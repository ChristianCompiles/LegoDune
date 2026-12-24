#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MyProjectGameMode.generated.h"

/**
 * Game mode for the Dune slice. Uses AMyProjectPlayerController and does not
 * spawn a default pawn: the controller possesses the placed characters itself.
 */
UCLASS()
class MYPROJECT_API AMyProjectGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyProjectGameMode();
};
