#include "Interaction/EEInteractable.h"

// Implementacoes padrao (usadas quando o Blueprint/classe nao sobrescreve)
void IEEInteractable::Interact_Implementation(AActor* Interactor)
{
}

bool IEEInteractable::CanInteract_Implementation(AActor* Interactor) const
{
	return true;
}

FText IEEInteractable::GetInteractionPrompt_Implementation() const
{
	return NSLOCTEXT("EE", "DefaultPrompt", "Interagir");
}
