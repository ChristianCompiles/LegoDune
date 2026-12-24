#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyProjectCharacter.h"
#include "MyProjectSwitch.generated.h"

class UBoxComponent;
class AMyProjectGate;

/**
 * A pressure plate that only one character role can activate. When a
 * character of RequiredRole steps on it, the linked gate opens. Other
 * characters have no effect.
 */
UCLASS()
class MYPROJECT_API AMyProjectSwitch : public AActor
{
	GENERATED_BODY()

public:
	AMyProjectSwitch();

	/** The only character role that can press this switch. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	EMyProjectCharacterRole RequiredRole = EMyProjectCharacterRole::BeneGesserit;

	/** The gate this switch opens. */
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "Puzzle")
	TObjectPtr<AMyProjectGate> LinkedGate;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Puzzle")
	TObjectPtr<UBoxComponent> Trigger;

	/** True once a matching character has pressed the switch. */
	UPROPERTY(BlueprintReadOnly, Category = "Puzzle")
	bool bPressed = false;

protected:
	UFUNCTION()
	void OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
