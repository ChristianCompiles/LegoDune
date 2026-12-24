#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyProjectPlayerController.generated.h"

class AMyProjectCharacter;

/**
 * Player controller for the slice. Collects every AMyProjectCharacter in the
 * level and cycles the player between them with the Tab key (LEGO-style
 * character switching). Enhanced Input can replace the key binding later.
 */
UCLASS()
class MYPROJECT_API AMyProjectPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** Switch to the next character in the roster. */
	UFUNCTION(BlueprintCallable, Category = "Switching")
	void SwitchCharacter();

	/** Characters the player can switch between. */
	UPROPERTY(BlueprintReadOnly, Category = "Switching")
	TArray<TObjectPtr<AMyProjectCharacter>> Roster;

	/** Index into Roster of the currently possessed character. */
	UPROPERTY(BlueprintReadOnly, Category = "Switching")
	int32 ActiveIndex = INDEX_NONE;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	void ActivateIndex(int32 Index);
};
