#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VisionCityCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class VISIONCITY_API AVisionCityCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AVisionCityCharacter();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
    TObjectPtr<UCameraComponent> FollowCamera;
};
