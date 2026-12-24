#include "MyProjectGate.h"
#include "Components/StaticMeshComponent.h"

AMyProjectGate::AMyProjectGate()
{
	PrimaryActorTick.bCanEverTick = false;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
}

void AMyProjectGate::Open()
{
	if (bOpen)
	{
		return;
	}
	bOpen = true;
	SetActorLocation(GetActorLocation() + FVector(0.f, 0.f, OpenHeight));
}
