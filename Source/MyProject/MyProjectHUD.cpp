#include "MyProjectHUD.h"
#include "MyProjectCharacter.h"
#include "MyProjectPlayerController.h"
#include "Engine/Engine.h"
#include "Engine/Canvas.h"

void AMyProjectHUD::DrawHUD()
{
	Super::DrawHUD();

	AMyProjectPlayerController* PC = Cast<AMyProjectPlayerController>(GetOwningPlayerController());
	if (!PC || !GEngine)
	{
		return;
	}

	UFont* Font = GEngine->GetSmallFont();
	const FLinearColor TextColor = FLinearColor::White;

	DrawText(FString::Printf(TEXT("Studs: %d"), PC->StudCount), TextColor, 40.f, 40.f, Font, 1.5f);

	FString ActiveName = TEXT("None");
	if (PC->Roster.IsValidIndex(PC->ActiveIndex))
	{
		if (const AMyProjectCharacter* Active = PC->Roster[PC->ActiveIndex].Get())
		{
			ActiveName = Active->DisplayName.ToString();
		}
	}

	DrawText(FString::Printf(TEXT("Playing: %s  (Tab: switch, Left click: strike)"), *ActiveName), TextColor, 40.f, 80.f, Font, 1.1f);
}
