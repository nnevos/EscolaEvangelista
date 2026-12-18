#pragma once

#include "CoreMinimal.h"
#include "Interaction/EEInteractableActor.h"
#include "EEDoor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEEOnDoorEvent, AEEDoor*, Door);

/**
 * Porta giratoria. O componente "Hinge" e a dobradica: no Blueprint, posicione
 * a malha (Mesh) para que a borda da porta fique sobre o Hinge e a folha se
 * estenda no eixo Y (seta verde).
 */
UCLASS(Blueprintable)
class ESCOLAEVANGELISTA_API AEEDoor : public AEEInteractableActor
{
	GENERATED_BODY()

public:
	AEEDoor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	TObjectPtr<USceneComponent> Hinge;

	// ---------- Estado ----------
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
	bool bLocked = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Porta")
	bool bStartsOpen = false;

	/** Se falso, depois de aberta a porta nao fecha mais. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta")
	bool bCanClose = true;

	// ---------- Animacao ----------
	/** Use valor negativo se a folha da porta foi montada para o lado -Y do Hinge. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Animacao", meta = (ClampMin = "-180", ClampMax = "180"))
	float OpenAngle = 95.f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Animacao", meta = (ClampMin = "0.05"))
	float OpenDuration = 0.9f;

	/** Abre para o lado oposto de quem interagiu. Se falso, sempre abre para +OpenAngle. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Animacao")
	bool bOpenAwayFromInteractor = true;

	// ---------- Textos ----------
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Textos")
	FText OpenPrompt = NSLOCTEXT("EE", "DoorOpen", "Abrir");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Textos")
	FText ClosePrompt = NSLOCTEXT("EE", "DoorClose", "Fechar");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Porta|Textos")
	FText LockedPrompt = NSLOCTEXT("EE", "DoorLocked", "Trancada");

	// ---------- Eventos ----------
	UPROPERTY(BlueprintAssignable, Category = "Porta")
	FEEOnDoorEvent OnDoorOpened;

	UPROPERTY(BlueprintAssignable, Category = "Porta")
	FEEOnDoorEvent OnDoorClosed;

	UPROPERTY(BlueprintAssignable, Category = "Porta")
	FEEOnDoorEvent OnDoorUnlocked;

	// ---------- Acoes ----------
	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Unlock();

	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Lock();

	/** Interactor pode ser nulo (abre para o lado positivo). */
	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Open(AActor* Interactor = nullptr);

	UFUNCTION(BlueprintCallable, Category = "Porta")
	void Close();

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool IsOpen() const { return bIsOpen; }

	UFUNCTION(BlueprintPure, Category = "Porta")
	bool IsLocked() const { return bLocked; }

	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractionPrompt_Implementation() const override;
	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void HandleInteract(AActor* Interactor) override;

	/** Jogador tentou abrir trancada: toque um som ou uma fala da Nick aqui. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Porta", meta = (DisplayName = "On Tried Locked"))
	void BP_OnTriedLocked(AActor* Interactor);

private:
	void StartRotation(float TargetYaw);

	bool bIsOpen = false;
	float CurrentYaw = 0.f;
	float StartYaw = 0.f;
	float TargetYawValue = 0.f;
	float AnimElapsed = 0.f;
};
