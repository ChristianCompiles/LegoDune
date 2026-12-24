#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MyProjectHUD.generated.h"

/**
 * Simple canvas HUD for the slice: shows the stud count and the active
 * character's name, with a reminder that Tab switches characters.
 */
UCLASS()
class MYPROJECT_API AMyProjectHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
