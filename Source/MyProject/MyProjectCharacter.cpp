#include "MyProjectCharacter.h"
#include "MyProjectBreakable.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

AMyProjectCharacter::AMyProjectCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

void AMyProjectCharacter::OnActivated_Implementation()
{
}

void AMyProjectCharacter::OnDeactivated_Implementation()
{
}

void AMyProjectCharacter::Strike()
{
	if (CharacterRole != EMyProjectCharacterRole::Fremen)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	const FVector Center = GetActorLocation() + GetActorForwardVector() * StrikeReach;
	TArray<FOverlapResult> Overlaps;
	const FCollisionShape Shape = FCollisionShape::MakeSphere(StrikeRadius);

	if (World->OverlapMultiByChannel(Overlaps, Center, FQuat::Identity, ECC_WorldDynamic, Shape))
	{
		for (const FOverlapResult& Result : Overlaps)
		{
			if (AMyProjectBreakable* Breakable = Cast<AMyProjectBreakable>(Result.GetActor()))
			{
				Breakable->Break();
			}
		}
	}
}
