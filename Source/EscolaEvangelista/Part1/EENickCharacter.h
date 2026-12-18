#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EENickCharacter.generated.h"

class UCameraComponent;
class USpotLightComponent;
class UEEInteractionComponent;
class UInputMappingContext;
class UInputAction;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEEOnFlashlightToggled, bool, bIsOn);

/**
 * Nick - protagonista da Parte 1. Primeira pessoa, sem combate.
 * Crie o Blueprint BP_Nick a partir desta classe e preencha os Input Actions.
 */
UCLASS()
class ESCOLAEVANGELISTA_API AEENickCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AEENickCharacter();

	// ---------- Componentes ----------
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	TObjectPtr<USpotLightComponent> Flashlight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	TObjectPtr<UEEInteractionComponent> Interaction;

	// ---------- Movimento (ajuste no Blueprint) ----------
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nick|Movimento", meta = (ClampMin = "0"))
	float WalkSpeed = 220.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nick|Movimento", meta = (ClampMin = "0"))
	float RunSpeed = 380.f;

	/** Desligue para cenas em que Nick nao pode correr. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nick|Movimento")
	bool bCanRun = true;

	// ---------- Lanterna ----------
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Nick|Lanterna")
	bool bHasFlashlight = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Nick|Lanterna")
	bool bFlashlightStartsOn = false;

	UPROPERTY(BlueprintAssignable, Category = "Nick|Lanterna")
	FEEOnFlashlightToggled OnFlashlightToggled;

	UFUNCTION(BlueprintCallable, Category = "Nick|Lanterna")
	void SetFlashlightOn(bool bOn);

	UFUNCTION(BlueprintPure, Category = "Nick|Lanterna")
	bool IsFlashlightOn() const;

	// ---------- Controle ----------
	/** Trava movimento/camera (para UI de puzzle, documentos, cutscenes). */
	UFUNCTION(BlueprintCallable, Category = "Nick|Controle")
	void SetGameplayInputLocked(bool bLocked);

	UFUNCTION(BlueprintPure, Category = "Nick|Controle")
	bool IsGameplayInputLocked() const { return bInputLocked; }

	// ---------- Input (preencha no Blueprint) ----------
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> DefaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> RunAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> FlashlightAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputAction> InventoryAction;

protected:
	virtual void BeginPlay() override;
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** O inventario sera feito depois; por enquanto o Blueprint decide o que abrir. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Nick", meta = (DisplayName = "On Inventory Pressed"))
	void BP_OnInventoryPressed();

private:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void InteractPressed();
	void RunStarted();
	void RunStopped();
	void FlashlightPressed();
	void InventoryPressed();

	bool bInputLocked = false;
};
