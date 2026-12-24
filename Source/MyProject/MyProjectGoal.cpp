#include "MyProjectGoal.h"
#include "MyProjectCharacter.h"
#include "MyProjectPlayerController.h"
#include "Components/BoxComponent.h"

AMyProjectGoal::AMyProjectGoal()
{
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetBoxExtent(FVector(150.f, 150.f, 150.f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = Trigger;

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AMyProjectGoal::OnGoalOverlap);
}

void AMyProjectGoal::OnGoalOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	const AMyProjectCharacter* Character = Cast<AMyProjectCharacter>(OtherActor);
	if (!Character)
	{
		return;
	}

	if (AMyProjectPlayerController* PC = Cast<AMyProjectPlayerController>(Character->GetController()))
	{
		PC->MarkLevelComplete();
	}
}
