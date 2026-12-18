#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EEUIFunctionLibrary.generated.h"

class APlayerController;
class UUserWidget;

/** Atalhos para abrir/fechar telas (cadeado, documentos, inventario). */
UCLASS()
class ESCOLAEVANGELISTA_API UEEUIFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** Mostra o mouse, manda o input para o widget e trava o personagem. */
	UFUNCTION(BlueprintCallable, Category = "Escola Evangelista|UI")
	static void EnterUIMode(APlayerController* PlayerController, UUserWidget* WidgetToFocus, bool bShowMouseCursor = true);

	/** Volta ao controle normal do jogo. */
	UFUNCTION(BlueprintCallable, Category = "Escola Evangelista|UI")
	static void ExitUIMode(APlayerController* PlayerController);
};
