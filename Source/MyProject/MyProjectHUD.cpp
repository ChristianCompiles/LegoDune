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

	if (PC->bLevelComplete)
	{
		const FVector2D Center = FVector2D(Canvas->SizeX * 0.5f, Canvas->SizeY * 0.5f);
		DrawText(TEXT("LEVEL COMPLETE"), FLinearColor::Yellow, Center.X - 180.f, Center.Y - 40.f, Font, 3.0f);
		DrawText(FString::Printf(TEXT("Studs collected: %d"), PC->StudCount), TextColor, Center.X - 140.f, Center.Y + 20.f, Font, 1.5f);
	}
}
