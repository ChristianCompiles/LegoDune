#include "MyProjectBreakable.h"
#include "MyProjectStud.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

AMyProjectBreakable::AMyProjectBreakable()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
}

void AMyProjectBreakable::Break()
{
	if (bBroken)
	{
		return;
	}
	bBroken = true;

	UWorld* World = GetWorld();
	if (World && StudClass)
	{
		const FVector Origin = GetActorLocation();
		for (int32 i = 0; i < StudCount; ++i)
		{
			const FVector2D Offset2D = FVector2D(FMath::FRandRange(-1.f, 1.f), FMath::FRandRange(-1.f, 1.f)).GetSafeNormal() * ScatterRadius * FMath::FRandRange(0.3f, 1.f);
			const FVector SpawnLocation = Origin + FVector(Offset2D.X, Offset2D.Y, 50.f);
			World->SpawnActor<AMyProjectStud>(StudClass, SpawnLocation, FRotator::ZeroRotator);
		}
	}

	Destroy();
}
