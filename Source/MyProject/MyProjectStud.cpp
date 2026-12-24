#include "MyProjectStud.h"
#include "MyProjectCharacter.h"
#include "MyProjectPlayerController.h"
#include "Components/SphereComponent.h"

AMyProjectStud::AMyProjectStud()
{
	PrimaryActorTick.bCanEverTick = false;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(40.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = Collision;

	Collision->OnComponentBeginOverlap.AddDynamic(this, &AMyProjectStud::OnPickupOverlap);
}

void AMyProjectStud::OnPickupOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	const AMyProjectCharacter* Character = Cast<AMyProjectCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	if (AMyProjectPlayerController* PC = Cast<AMyProjectPlayerController>(Character->GetController()))
	{
		PC->AddStuds(Value);
		Destroy();
	}
}
