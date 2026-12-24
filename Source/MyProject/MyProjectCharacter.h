#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyProjectCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;

/** The two playable characters in the vertical slice. */
UENUM(BlueprintType)
enum class EMyProjectCharacterRole : uint8
{
	Fremen UMETA(DisplayName = "Fremen Warrior"),
	BeneGesserit UMETA(DisplayName = "Bene Gesserit Acolyte")
};

/**
 * Base character for the Dune LEGO-style slice.
 * Blueprint subclasses set the role and tuning. Character switching
 * is handled by AMyProjectPlayerController.
 */
UCLASS(Abstract, Blueprintable)
class MYPROJECT_API AMyProjectCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMyProjectCharacter();

	/** Which slice character this pawn represents. Set in each Blueprint subclass. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character")
	EMyProjectCharacterRole CharacterRole = EMyProjectCharacterRole::Fremen;

	/** Display name shown in the switch UI. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Character")
	FText DisplayName;

	/** Third-person camera boom. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	/** Follow camera attached to the boom. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	/** Called when this character becomes the player's active pawn. */
	UFUNCTION(BlueprintNativeEvent, Category = "Character")
	void OnActivated();
	virtual void OnActivated_Implementation();

	/** Called when another character takes over from this one. */
	UFUNCTION(BlueprintNativeEvent, Category = "Character")
	void OnDeactivated();
	virtual void OnDeactivated_Implementation();
};
