#include "Vehicles/VisionCityVehicle.h"

#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "GameFramework/SpringArmComponent.h"

AVisionCityVehicle::AVisionCityVehicle()
{
    PrimaryActorTick.bCanEverTick = true;

    VehicleBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("VehicleBody"));
    SetRootComponent(VehicleBody);
    VehicleBody->SetCollisionProfileName(TEXT("Pawn"));
    VehicleBody->SetSimulatePhysics(false);
    VehicleBody->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
    VehicleBody->SetRelativeScale3D(FVector(2.2f, 1.0f, 0.55f));

    Movement = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("VehicleMovement"));
    Movement->MaxSpeed = 1800.0f;
    Movement->Acceleration = 1800.0f;
    Movement->Deceleration = 900.0f;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 650.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 180.0f));
    CameraBoom->bUsePawnControlRotation = true;

    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    AutoPossessPlayer = EAutoReceiveInput::Disabled;
}

void AVisionCityVehicle::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);

    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AVisionCityVehicle::Throttle);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AVisionCityVehicle::Steer);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &APawn::AddControllerYawInput);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AVisionCityVehicle::Interact);
}

void AVisionCityVehicle::EnterVehicle(ACharacter* Character)
{
    if (!IsValid(Character) || Driver.IsValid() || !Character->GetController())
    {
        return;
    }

    Driver = Character;
    Character->GetCharacterMovement()->DisableMovement();
    Character->SetActorEnableCollision(false);
    Character->SetActorHiddenInGame(true);

    Character->GetController()->Possess(this);
}

void AVisionCityVehicle::Interact()
{
    AController* VehicleController = GetController();
    ACharacter* Character = Driver.Get();

    if (!VehicleController || !Character)
    {
        return;
    }

    const FVector ExitLocation = GetActorLocation()
        - GetActorRightVector() * 180.0f
        + FVector(0.0f, 0.0f, 80.0f);

    Character->SetActorLocation(ExitLocation, false, nullptr, ETeleportType::TeleportPhysics);
    Character->SetActorHiddenInGame(false);
    Character->SetActorEnableCollision(true);
    Character->GetCharacterMovement()->SetMovementMode(MOVE_Walking);

    Driver.Reset();
    VehicleController->Possess(Character);
}

void AVisionCityVehicle::Throttle(float Value)
{
    if (FMath::Abs(Value) > KINDA_SMALL_NUMBER)
    {
        AddMovementInput(GetActorForwardVector(), Value);
    }
}

void AVisionCityVehicle::Steer(float Value)
{
    if (FMath::Abs(Value) > KINDA_SMALL_NUMBER && GetWorld())
    {
        const float SpeedFactor = FMath::Clamp(Movement->Velocity.Size() / 500.0f, 0.25f, 1.0f);
        AddActorLocalRotation(FRotator(0.0f, Value * SteeringSpeed * SpeedFactor * GetWorld()->GetDeltaSeconds(), 0.0f));
    }
}
