#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyProjectPlayerController.generated.h"

class AMyProjectCharacter;

/**
 * Player controller for the slice. Collects every AMyProjectCharacter in the
 * level, cycles the player between them with Tab (LEGO-style character
 * switching), routes left-click to the active character's strike, and keeps
 * the stud count. Enhanced Input can replace these key bindings later.
 */
UCLASS()
class MYPROJECT_API AMyProjectPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** Switch to the next character in the roster. */
	UFUNCTION(BlueprintCallable, Category = "Switching")
	void SwitchCharacter();

	/** Add studs to the player's total. */
	UFUNCTION(BlueprintCallable, Category = "Studs")
	void AddStuds(int32 Amount);

	/** Characters the player can switch between. */
	UPROPERTY(BlueprintReadOnly, Category = "Switching")
	TArray<TObjectPtr<AMyProjectCharacter>> Roster;

	/** Index into Roster of the currently possessed character. */
	UPROPERTY(BlueprintReadOnly, Category = "Switching")
	int32 ActiveIndex = INDEX_NONE;

	/** Total studs collected this session. */
	UPROPERTY(BlueprintReadOnly, Category = "Studs")
	int32 StudCount = 0;

	/** Set once any character reaches the level goal. */
	UPROPERTY(BlueprintReadOnly, Category = "Goal")
	bool bLevelComplete = false;

	/** Mark the level as complete. Called by AMyProjectGoal. */
	UFUNCTION(BlueprintCallable, Category = "Goal")
	void MarkLevelComplete();

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

private:
	void ActivateIndex(int32 Index);
	void StrikeActive();
};
