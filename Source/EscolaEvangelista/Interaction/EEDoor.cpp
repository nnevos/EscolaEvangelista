#include "Interaction/EEDoor.h"
#include "Components/StaticMeshComponent.h"

AEEDoor::AEEDoor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false; // so liga durante a animacao

	Hinge = CreateDefaultSubobject<USceneComponent>(TEXT("Hinge"));
	Hinge->SetupAttachment(Root);

	// A malha passa a girar junto com a dobradica
	Mesh->SetupAttachment(Hinge);
}

void AEEDoor::BeginPlay()
{
	Super::BeginPlay();

	if (bStartsOpen)
	{
		bIsOpen = true;
		CurrentYaw = OpenAngle;
		Hinge->SetRelativeRotation(FRotator(0.f, CurrentYaw, 0.f));
	}
}

bool AEEDoor::CanInteract_Implementation(AActor* Interactor) const
{
	if (!bInteractionEnabled)
	{
		return false;
	}
	// Porta aberta que nao fecha: nada a fazer
	return !(bIsOpen && !bCanClose);
}

FText AEEDoor::GetInteractionPrompt_Implementation() const
{
	if (bLocked)
	{
		return LockedPrompt;
	}
	return bIsOpen ? ClosePrompt : OpenPrompt;
}

void AEEDoor::HandleInteract(AActor* Interactor)
{
	if (bLocked)
	{
		BP_OnTriedLocked(Interactor);
		return;
	}

	if (bIsOpen)
	{
		Close();
	}
	else
	{
		Open(Interactor);
	}
}

void AEEDoor::Unlock()
{
	if (bLocked)
	{
		bLocked = false;
		OnDoorUnlocked.Broadcast(this);
	}
}

void AEEDoor::Lock()
{
	bLocked = true;
}

void AEEDoor::Open(AActor* Interactor)
{
	if (bLocked || bIsOpen)
	{
		return;
	}

	float Direction = 1.f;
	if (bOpenAwayFromInteractor && Interactor)
	{
		// A folha da porta se estende no eixo +Y do Hinge. Yaw positivo empurra a folha
		// para -X; entao, se quem abre esta em +X (na frente), gira positivo (para longe).
		const FVector ToInteractor = Interactor->GetActorLocation() - Hinge->GetComponentLocation();
		Direction = FVector::DotProduct(ToInteractor, Hinge->GetForwardVector()) >= 0.f ? 1.f : -1.f;
	}

	bIsOpen = true;
	StartRotation(OpenAngle * Direction);
	OnDoorOpened.Broadcast(this);
}

void AEEDoor::Close()
{
	if (!bIsOpen || !bCanClose)
	{
		return;
	}

	bIsOpen = false;
	StartRotation(0.f);
	OnDoorClosed.Broadcast(this);
}

void AEEDoor::StartRotation(float TargetYaw)
{
	StartYaw = CurrentYaw;
	TargetYawValue = TargetYaw;
	AnimElapsed = 0.f;
	SetActorTickEnabled(true);
}

void AEEDoor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	AnimElapsed += DeltaSeconds;
	const float Alpha = FMath::Clamp(AnimElapsed / OpenDuration, 0.f, 1.f);
	// Ease in/out para a porta nao parecer mecanica
	CurrentYaw = FMath::InterpEaseInOut(StartYaw, TargetYawValue, Alpha, 2.f);
	Hinge->SetRelativeRotation(FRotator(0.f, CurrentYaw, 0.f));

	if (Alpha >= 1.f)
	{
		SetActorTickEnabled(false);
	}
}
