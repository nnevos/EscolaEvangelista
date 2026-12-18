#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EEInteractionComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEEOnFocusChanged, AActor*, NewFocus, FText, Prompt);

/**
 * Faz um trace a partir da camera do jogador para achar objetos interagiveis.
 * Use o evento OnFocusChanged no widget do HUD para mostrar/esconder o prompt.
 */
UCLASS(ClassGroup = (EscolaEvangelista), meta = (BlueprintSpawnableComponent))
class ESCOLAEVANGELISTA_API UEEInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UEEInteractionComponent();

	/** Distancia maxima de interacao (cm). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interacao", meta = (ClampMin = "50"))
	float InteractionRange = 200.f;

	/** Raio do trace. 0 = linha fina; valores pequenos (5-10) facilitam mirar em objetos pequenos. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interacao", meta = (ClampMin = "0"))
	float TraceRadius = 8.f;

	/** Desenha o trace na tela para debug. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Interacao|Debug")
	bool bDrawDebug = false;

	/** Disparado quando o objeto em foco muda (NewFocus pode ser nulo). */
	UPROPERTY(BlueprintAssignable, Category = "Interacao")
	FEEOnFocusChanged OnFocusChanged;

	/** Tenta interagir com o objeto em foco. Retorna true se interagiu. */
	UFUNCTION(BlueprintCallable, Category = "Interacao")
	bool TryInteract();

	UFUNCTION(BlueprintPure, Category = "Interacao")
	AActor* GetFocusedActor() const { return FocusedActor.Get(); }

	/** Liga/desliga a busca (ex.: desligar durante cutscenes ou UI aberta). */
	UFUNCTION(BlueprintCallable, Category = "Interacao")
	void SetInteractionEnabled(bool bEnabled);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	AActor* FindInteractable() const;
	void SetFocus(AActor* NewFocus);

	TWeakObjectPtr<AActor> FocusedActor;
	bool bInteractionEnabled = true;
};
