#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/EEInteractable.h"
#include "EEInteractableActor.generated.h"

class UStaticMeshComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEEOnInteracted, AEEInteractableActor*, Interactable, AActor*, Interactor);

/**
 * Base para objetos interagiveis (bilhetes, interruptores, gavetas...).
 * Crie um Blueprint filho, troque a malha e use o evento "On Interacted".
 */
UCLASS(Abstract, Blueprintable)
class ESCOLAEVANGELISTA_API AEEInteractableActor : public AActor, public IEEInteractable
{
	GENERATED_BODY()

public:
	AEEInteractableActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Componentes")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Texto mostrado ao olhar para o objeto. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interacao")
	FText PromptText = NSLOCTEXT("EE", "Examine", "Examinar");

	/** Se falso, o objeto ignora o jogador. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interacao")
	bool bInteractionEnabled = true;

	/** Se verdadeiro, desativa a interacao depois do primeiro uso. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interacao")
	bool bSingleUse = false;

	/** Disparado em toda interacao (util para ligar eventos no Level Blueprint). */
	UPROPERTY(BlueprintAssignable, Category = "Interacao")
	FEEOnInteracted OnInteractedDelegate;

	// IEEInteractable
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual FText GetInteractionPrompt_Implementation() const override;

protected:
	/** Implemente no Blueprint: o que acontece ao interagir. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Interacao", meta = (DisplayName = "On Interacted"))
	void BP_OnInteracted(AActor* Interactor);

	/** Para classes C++ filhas. Chamado antes do evento de Blueprint. */
	virtual void HandleInteract(AActor* Interactor) {}
};
