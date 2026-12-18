#include "Interaction/EEInteractableActor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

AEEInteractableActor::AEEInteractableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);
	// O trace de interacao usa o canal Visibility
	Mesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
}

void AEEInteractableActor::Interact_Implementation(AActor* Interactor)
{
	if (bSingleUse)
	{
		bInteractionEnabled = false;
	}

	HandleInteract(Interactor);
	BP_OnInteracted(Interactor);
	OnInteractedDelegate.Broadcast(this, Interactor);
}

bool AEEInteractableActor::CanInteract_Implementation(AActor* Interactor) const
{
	return bInteractionEnabled;
}

FText AEEInteractableActor::GetInteractionPrompt_Implementation() const
{
	return PromptText;
}
