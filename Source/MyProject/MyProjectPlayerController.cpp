#include "MyProjectPlayerController.h"
#include "MyProjectCharacter.h"
#include "Components/InputComponent.h"
#include "EngineUtils.h"

void AMyProjectPlayerController::BeginPlay()
{
	Super::BeginPlay();

	Roster.Reset();
	for (TActorIterator<AMyProjectCharacter> It(GetWorld()); It; ++It)
	{
		Roster.Add(*It);
	}

	if (Roster.Num() > 0)
	{
		ActivateIndex(0);
	}
}

void AMyProjectPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (InputComponent)
	{
		InputComponent->BindKey(EKeys::Tab, IE_Pressed, this, &AMyProjectPlayerController::SwitchCharacter);
		InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &AMyProjectPlayerController::StrikeActive);
	}
}

void AMyProjectPlayerController::SwitchCharacter()
{
	if (Roster.Num() < 2)
	{
		return;
	}

	ActivateIndex((ActiveIndex + 1) % Roster.Num());
}

void AMyProjectPlayerController::AddStuds(int32 Amount)
{
	StudCount += Amount;
}

void AMyProjectPlayerController::StrikeActive()
{
	if (AMyProjectCharacter* Active = Cast<AMyProjectCharacter>(GetPawn()))
	{
		Active->Strike();
	}
}

void AMyProjectPlayerController::MarkLevelComplete()
{
	bLevelComplete = true;
}

void AMyProjectPlayerController::ActivateIndex(int32 Index)
{
	if (!Roster.IsValidIndex(Index))
	{
		return;
	}

	if (AMyProjectCharacter* Current = Roster.IsValidIndex(ActiveIndex) ? Roster[ActiveIndex].Get() : nullptr)
	{
		Current->OnDeactivated();
	}

	AMyProjectCharacter* Next = Roster[Index].Get();
	if (!Next)
	{
		return;
	}

	UnPossess();
	Possess(Next);
	ActiveIndex = Index;
	Next->OnActivated();
}
