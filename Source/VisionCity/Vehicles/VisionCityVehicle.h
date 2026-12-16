#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "VisionCityVehicle.generated.h"

class ACharacter;
class UCameraComponent;
class UFloatingPawnMovement;
class USpringArmComponent;
class UStaticMeshComponent;
class UPrimitiveComponent;

UCLASS()
class VISIONCITY_API AVisionCityVehicle : public APawn
{
    GENERATED_BODY()

public:
    AVisionCityVehicle();

    void EnterVehicle(ACharacter* Character);

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void Throttle(float Value);
    void Steer(float Value);
    void Interact();

    UFUNCTION()
    void HandleVehicleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
        UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);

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

    UPROPERTY(EditAnywhere, Category = "Vehicle|Collision", meta = (ClampMin = "0.0", ClampMax = "1.0"))
    float ImpactSpeedRetention = 0.22f;

    TWeakObjectPtr<ACharacter> Driver;
};
