#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "VisionCityVehicle.generated.h"

class UCameraComponent;
class UFloatingPawnMovement;
class USpringArmComponent;
class UStaticMeshComponent;

/**
 * Lightweight arcade vehicle prototype.
 * Uses the existing MoveForward / MoveRight axis mappings so the default
 * Unreal virtual joystick can drive it on Android.
 */
UCLASS()
class VISIONCITY_API AVisionCityVehicle : public APawn
{
    GENERATED_BODY()

public:
    AVisionCityVehicle();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void Throttle(float Value);
    void Steer(float Value);

    UPROPERTY(VisibleAnywhere, Category = "Vehicle")
    TObjectPtr<UStaticMeshComponent> VehicleBody;

    UPROPERTY(VisibleAnywhere, Category = "Vehicle")
    TObjectPtr<UFloatingPawnMovement> Movement;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, Category = "Camera")
    TObjectPtr<UCameraComponent> FollowCamera;

    UPROPERTY(EditAnywhere, Category = "Vehicle|Handling", meta = (ClampMin = "0.0"))
    float SteeringSpeed = 100.0f;
};
