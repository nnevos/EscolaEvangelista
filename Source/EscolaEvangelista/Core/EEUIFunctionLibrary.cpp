#include "Core/EEUIFunctionLibrary.h"
#include "Part1/EENickCharacter.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"

void UEEUIFunctionLibrary::EnterUIMode(APlayerController* PlayerController, UUserWidget* WidgetToFocus, bool bShowMouseCursor)
{
	if (!PlayerController)
	{
		return;
	}

	FInputModeUIOnly Mode;
	if (WidgetToFocus)
	{
		Mode.SetWidgetToFocus(WidgetToFocus->TakeWidget());
	}
	Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	PlayerController->SetInputMode(Mode);
	PlayerController->SetShowMouseCursor(bShowMouseCursor);

	if (AEENickCharacter* Nick = Cast<AEENickCharacter>(PlayerController->GetPawn()))
	{
		Nick->SetGameplayInputLocked(true);
	}
}

void UEEUIFunctionLibrary::ExitUIMode(APlayerController* PlayerController)
{
	if (!PlayerController)
	{
		return;
	}

	PlayerController->SetInputMode(FInputModeGameOnly());
	PlayerController->SetShowMouseCursor(false);

	if (AEENickCharacter* Nick = Cast<AEENickCharacter>(PlayerController->GetPawn()))
	{
		Nick->SetGameplayInputLocked(false);
	}
}
