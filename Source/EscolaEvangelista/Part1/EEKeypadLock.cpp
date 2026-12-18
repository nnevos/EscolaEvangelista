#include "Part1/EEKeypadLock.h"
#include "Interaction/EEDoor.h"
#include "EscolaEvangelista.h"

AEEKeypadLock::AEEKeypadLock()
{
	PromptText = NSLOCTEXT("EE", "KeypadPrompt", "Usar cadeado");
}

void AEEKeypadLock::HandleInteract(AActor* Interactor)
{
	if (!bSolved)
	{
		BP_OpenKeypadUI(Interactor);
	}
}

bool AEEKeypadLock::SubmitCode(const FString& Attempt)
{
	if (bSolved)
	{
		return true;
	}

	if (Attempt.TrimStartAndEnd() != Code)
	{
		++FailedAttempts;
		BP_OnCodeWrong(FailedAttempts);
		return false;
	}

	bSolved = true;
	bInteractionEnabled = false;

	if (LinkedDoor)
	{
		LinkedDoor->Unlock();
		if (bOpenDoorWhenSolved)
		{
			LinkedDoor->Open(nullptr);
		}
	}
	else
	{
		UE_LOG(LogEE, Warning, TEXT("%s: resolvido, mas nenhuma LinkedDoor foi definida."), *GetName());
	}

	BP_OnCodeCorrect();
	OnSolved.Broadcast(this);
	return true;
}
