#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "EEInteractable.generated.h"

/**
 * Interface de qualquer coisa que o jogador pode usar/examinar.
 * Pode ser implementada em C++ ou direto em um Blueprint (Class Settings > Interfaces).
 */
UINTERFACE(MinimalAPI, Blueprintable)
class UEEInteractable : public UInterface
{
	GENERATED_BODY()
};

class ESCOLAEVANGELISTA_API IEEInteractable
{
	GENERATED_BODY()

public:
	/** Executa a interacao. Interactor = quem interagiu (Nick ou agente). */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interacao")
	void Interact(AActor* Interactor);

	/** Se falso, o objeto nao recebe foco nem mostra o prompt. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interacao")
	bool CanInteract(AActor* Interactor) const;

	/** Texto exibido na tela, ex.: "Examinar", "Abrir porta". */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interacao")
	FText GetInteractionPrompt() const;
};
