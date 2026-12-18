#pragma once

#include "CoreMinimal.h"
#include "Interaction/EEInteractableActor.h"
#include "EEKeypadLock.generated.h"

class AEEDoor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEEOnKeypadSolved, AEEKeypadLock*, Keypad);

/**
 * Cadeado numerico (Puzzle 1 - Almoxarifado).
 * Ao interagir, dispara "Open Keypad UI": crie o widget no Blueprint e chame
 * "Submit Code" com o que o jogador digitou.
 */
UCLASS(Blueprintable)
class ESCOLAEVANGELISTA_API AEEKeypadLock : public AEEInteractableActor
{
	GENERATED_BODY()

public:
	AEEKeypadLock();

	/** Senha correta. Use so digitos (ex.: "1987"). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Cadeado")
	FString Code = TEXT("0000");

	/** Porta destrancada ao acertar (selecione no level). */
	UPROPERTY(EditInstanceOnly, BlueprintReadOnly, Category = "Cadeado")
	TObjectPtr<AEEDoor> LinkedDoor;

	/** Alem de destrancar, abre a porta automaticamente. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Cadeado")
	bool bOpenDoorWhenSolved = false;

	UPROPERTY(BlueprintAssignable, Category = "Cadeado")
	FEEOnKeypadSolved OnSolved;

	/** Confere a tentativa. Retorna true se acertou. */
	UFUNCTION(BlueprintCallable, Category = "Cadeado")
	bool SubmitCode(const FString& Attempt);

	UFUNCTION(BlueprintPure, Category = "Cadeado")
	bool IsSolved() const { return bSolved; }

	UFUNCTION(BlueprintPure, Category = "Cadeado")
	int32 GetCodeLength() const { return Code.Len(); }

	UFUNCTION(BlueprintPure, Category = "Cadeado")
	int32 GetFailedAttempts() const { return FailedAttempts; }

protected:
	virtual void HandleInteract(AActor* Interactor) override;

	/** Abra o widget do teclado aqui (use "Enter UI Mode"). */
	UFUNCTION(BlueprintImplementableEvent, Category = "Cadeado", meta = (DisplayName = "Open Keypad UI"))
	void BP_OpenKeypadUI(AActor* Interactor);

	UFUNCTION(BlueprintImplementableEvent, Category = "Cadeado", meta = (DisplayName = "On Code Correct"))
	void BP_OnCodeCorrect();

	UFUNCTION(BlueprintImplementableEvent, Category = "Cadeado", meta = (DisplayName = "On Code Wrong"))
	void BP_OnCodeWrong(int32 Attempts);

private:
	UPROPERTY(VisibleInstanceOnly, Category = "Cadeado")
	bool bSolved = false;

	int32 FailedAttempts = 0;
};
