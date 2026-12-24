#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyProjectBreakable.generated.h"

class UStaticMeshComponent;
class AMyProjectStud;

/**
 * A brick structure that the Fremen can break with a strike. Breaking it
 * removes it and scatters studs around its position.
 */
UCLASS()
class MYPROJECT_API AMyProjectBreakable : public AActor
{
	GENERATED_BODY()

public:
	AMyProjectBreakable();

	/** Stud class to spawn when broken. Set to BP_Stud or the C++ AMyProjectStud. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Breakable")
	TSubclassOf<AMyProjectStud> StudClass;

	/** How many studs spill out when broken. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Breakable")
	int32 StudCount = 5;

	/** Radius over which the studs are scattered. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Breakable")
	float ScatterRadius = 150.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Breakable")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Break this structure: spawn studs and remove the actor. Does nothing if already broken. */
	UFUNCTION(BlueprintCallable, Category = "Breakable")
	void Break();

private:
	bool bBroken = false;
};
