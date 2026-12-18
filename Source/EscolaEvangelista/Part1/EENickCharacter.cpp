#include "Part1/EENickCharacter.h"
#include "EscolaEvangelista.h"
#include "Interaction/EEInteractionComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

AEENickCharacter::AEENickCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(34.f, 88.f);

	// Primeira pessoa: o corpo gira com a camera
	bUseControllerRotationYaw = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, 64.f));
	FirstPersonCamera->bUsePawnControlRotation = true;
	FirstPersonCamera->SetFieldOfView(80.f);

	Flashlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("Flashlight"));
	Flashlight->SetupAttachment(FirstPersonCamera);
	Flashlight->SetRelativeLocation(FVector(10.f, 15.f, -10.f));
	Flashlight->SetIntensity(3000.f);
	Flashlight->SetAttenuationRadius(1500.f);
	Flashlight->SetInnerConeAngle(10.f);
	Flashlight->SetOuterConeAngle(24.f);
	Flashlight->SetVisibility(false);

	Interaction = CreateDefaultSubobject<UEEInteractionComponent>(TEXT("Interaction"));

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AEENickCharacter::BeginPlay()
{
	Super::BeginPlay();

	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	SetFlashlightOn(bHasFlashlight && bFlashlightStartsOn);
}

void AEENickCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (const APlayerController* PC = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
			else
			{
				UE_LOG(LogEE, Warning, TEXT("%s: DefaultMappingContext nao foi definido no Blueprint."), *GetName());
			}
		}
	}
}

void AEENickCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!Input)
	{
		UE_LOG(LogEE, Error, TEXT("%s: o projeto precisa usar Enhanced Input."), *GetName());
		return;
	}

	if (MoveAction)       Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AEENickCharacter::Move);
	if (LookAction)       Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &AEENickCharacter::Look);
	if (InteractAction)   Input->BindAction(InteractAction, ETriggerEvent::Started, this, &AEENickCharacter::InteractPressed);
	if (FlashlightAction) Input->BindAction(FlashlightAction, ETriggerEvent::Started, this, &AEENickCharacter::FlashlightPressed);
	if (InventoryAction)  Input->BindAction(InventoryAction, ETriggerEvent::Started, this, &AEENickCharacter::InventoryPressed);
	if (RunAction)
	{
		Input->BindAction(RunAction, ETriggerEvent::Started, this, &AEENickCharacter::RunStarted);
		Input->BindAction(RunAction, ETriggerEvent::Completed, this, &AEENickCharacter::RunStopped);
	}
}

void AEENickCharacter::Move(const FInputActionValue& Value)
{
	if (bInputLocked)
	{
		return;
	}
	const FVector2D Axis = Value.Get<FVector2D>();
	AddMovementInput(GetActorForwardVector(), Axis.Y);
	AddMovementInput(GetActorRightVector(), Axis.X);
}

void AEENickCharacter::Look(const FInputActionValue& Value)
{
	if (bInputLocked)
	{
		return;
	}
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X);
	AddControllerPitchInput(Axis.Y);
}

void AEENickCharacter::InteractPressed()
{
	if (!bInputLocked && Interaction)
	{
		Interaction->TryInteract();
	}
}

void AEENickCharacter::RunStarted()
{
	if (bCanRun && !bInputLocked)
	{
		GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
	}
}

void AEENickCharacter::RunStopped()
{
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AEENickCharacter::FlashlightPressed()
{
	if (bHasFlashlight && !bInputLocked)
	{
		SetFlashlightOn(!IsFlashlightOn());
	}
}

void AEENickCharacter::InventoryPressed()
{
	BP_OnInventoryPressed();
}

void AEENickCharacter::SetFlashlightOn(bool bOn)
{
	const bool bNewState = bOn && bHasFlashlight;
	if (Flashlight && Flashlight->IsVisible() != bNewState)
	{
		Flashlight->SetVisibility(bNewState);
		OnFlashlightToggled.Broadcast(bNewState);
	}
}

bool AEENickCharacter::IsFlashlightOn() const
{
	return Flashlight && Flashlight->IsVisible();
}

void AEENickCharacter::SetGameplayInputLocked(bool bLocked)
{
	bInputLocked = bLocked;
	if (bLocked)
	{
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
		GetCharacterMovement()->StopMovementImmediately();
	}
	if (Interaction)
	{
		Interaction->SetInteractionEnabled(!bLocked);
	}
}
