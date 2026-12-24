#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyProjectGoal.generated.h"

class UBoxComponent;

/**
 * Level goal. When any character reaches it, the player's controller is
 * marked as having completed the level.
 */
UCLASS()
class MYPROJECT_API AMyProjectGoal : public AActor
{
	GENERATED_BODY()

public:
	AMyProjectGoal();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Goal")
	TObjectPtr<UBoxComponent> Trigger;

protected:
	UFUNCTION()
	void OnGoalOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
