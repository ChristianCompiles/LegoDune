#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyProjectStud.generated.h"

class USphereComponent;

/**
 * A collectible stud. Overlapping it with a player's character adds its
 * value to the player's stud count and removes the stud.
 */
UCLASS()
class MYPROJECT_API AMyProjectStud : public AActor
{
	GENERATED_BODY()

public:
	AMyProjectStud();

	/** How many studs this pickup is worth. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stud")
	int32 Value = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stud")
	TObjectPtr<USphereComponent> Collision;

protected:
	UFUNCTION()
	void OnPickupOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
