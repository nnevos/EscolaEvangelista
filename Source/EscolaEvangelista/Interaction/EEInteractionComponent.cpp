#include "Interaction/EEInteractionComponent.h"
#include "Interaction/EEInteractable.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Controller.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "DrawDebugHelpers.h"

UEEInteractionComponent::UEEInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	// Nao precisa rodar todo frame; 20x por segundo e suficiente para o prompt.
	PrimaryComponentTick.TickInterval = 0.05f;
}

void UEEInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	SetFocus(bInteractionEnabled ? FindInteractable() : nullptr);
}

AActor* UEEInteractionComponent::FindInteractable() const
{
	const APawn* Pawn = Cast<APawn>(GetOwner());
	if (!Pawn || !Pawn->IsLocallyControlled())
	{
		return nullptr;
	}

	const AController* Controller = Pawn->GetController();
	if (!Controller)
	{
		return nullptr;
	}

	// Ponto de vista da camera (funciona em 1a e 3a pessoa)
	FVector ViewLocation;
	FRotator ViewRotation;
	Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);

	// Em 3a pessoa a camera fica atras do personagem: soma a distancia ate ele ao alcance.
	const float CameraToPawn = FVector::Dist(ViewLocation, Pawn->GetActorLocation());
	const float Range = InteractionRange + (CameraToPawn > 100.f ? CameraToPawn : 0.f);

	const FVector Start = ViewLocation;
	const FVector End = Start + ViewRotation.Vector() * Range;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(EEInteraction), false, Pawn);

	FHitResult Hit;
	const bool bHit = TraceRadius > 0.f
		? GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Visibility, FCollisionShape::MakeSphere(TraceRadius), Params)
		: GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	if (bDrawDebug)
	{
		DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End, bHit ? FColor::Green : FColor::Red, false, 0.1f);
	}

	AActor* HitActor = bHit ? Hit.GetActor() : nullptr;
	if (HitActor && HitActor->Implements<UEEInteractable>()
		&& IEEInteractable::Execute_CanInteract(HitActor, GetOwner()))
	{
		return HitActor;
	}
	return nullptr;
}

void UEEInteractionComponent::SetFocus(AActor* NewFocus)
{
	if (FocusedActor.Get() == NewFocus)
	{
		return;
	}

	FocusedActor = NewFocus;
	const FText Prompt = NewFocus ? IEEInteractable::Execute_GetInteractionPrompt(NewFocus) : FText::GetEmpty();
	OnFocusChanged.Broadcast(NewFocus, Prompt);
}

bool UEEInteractionComponent::TryInteract()
{
	AActor* Target = FocusedActor.Get();
	if (!bInteractionEnabled || !Target)
	{
		return false;
	}

	if (!IEEInteractable::Execute_CanInteract(Target, GetOwner()))
	{
		return false;
	}

	IEEInteractable::Execute_Interact(Target, GetOwner());

	// O estado do objeto pode ter mudado (porta abriu, item coletado): atualiza o prompt.
	FocusedActor = nullptr;
	SetFocus(FindInteractable());
	return true;
}

void UEEInteractionComponent::SetInteractionEnabled(bool bEnabled)
{
	bInteractionEnabled = bEnabled;
	if (!bEnabled)
	{
		SetFocus(nullptr);
	}
}
