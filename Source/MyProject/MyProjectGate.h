#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyProjectGate.generated.h"

class UStaticMeshComponent;

/**
 * A blocking gate that rises out of the way when opened. Opened by an
 * AMyProjectSwitch that a matching character has activated.
 */
UCLASS()
class MYPROJECT_API AMyProjectGate : public AActor
{
	GENERATED_BODY()

public:
	AMyProjectGate();

	/** How far the gate rises when opened, in Unreal units. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gate")
	float OpenHeight = 400.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Gate")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Raise the gate. Does nothing if it is already open. */
	UFUNCTION(BlueprintCallable, Category = "Gate")
	void Open();

	UPROPERTY(BlueprintReadOnly, Category = "Gate")
	bool bOpen = false;
};
