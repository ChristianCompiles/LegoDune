#include "MyProjectSwitch.h"
#include "MyProjectGate.h"
#include "Components/BoxComponent.h"

AMyProjectSwitch::AMyProjectSwitch()
{
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetBoxExtent(FVector(100.f, 100.f, 20.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = Trigger;

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AMyProjectSwitch::OnTriggerOverlap);
}

void AMyProjectSwitch::OnTriggerOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bPressed)
	{
		return;
	}

	const AMyProjectCharacter* Character = Cast<AMyProjectCharacter>(OtherActor);
	if (!Character || Character->CharacterRole != RequiredRole)
	{
		return;
	}

	bPressed = true;
	if (LinkedGate)
	{
		LinkedGate->Open();
	}
}
