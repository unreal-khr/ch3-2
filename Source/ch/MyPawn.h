#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "MyPawn.generated.h"

class UCapsuleComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class CH_API AMyPawn : public APawn
{
    GENERATED_BODY()

  public:
    AMyPawn();

    UPROPERTY(VisibleAnywhere)
    UCapsuleComponent *CapsuleComp;
    UPROPERTY(VisibleAnywhere)
    USkeletalMeshComponent *SkeletalMeshComp;
    UPROPERTY(VisibleAnywhere)
    USpringArmComponent *SpringArmComp;
    UPROPERTY(VisibleAnywhere)
    UCameraComponent *CameraComp;

    UPROPERTY(EditAnywhere, Category = "Movement")
    float MoveSpeed;
    UPROPERTY(EditAnywhere, Category = "Movement")
    float LookSpeed;
    UPROPERTY(EditAnywhere, Category = "Movement")
    float RollSpeed;
    UPROPERTY(EditAnywhere, Category = "Movement")
    float FallSpeed;
    UPROPERTY(EditAnywhere, Category = "Movement")
    bool bIsGround;
    UPROPERTY(EditAnywhere, Category = "Movement")
    float Gravity;
    UPROPERTY(EditAnywhere, Category = "Movement")
    float UpThrust;
    UPROPERTY(EditAnywhere, Category = "Movement")
    float AirControlRatio;

    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(
        class UInputComponent *PlayerInputComponent) override;

    UFUNCTION()
    void Move(const FInputActionValue &value);
    UFUNCTION()
    void Look(const FInputActionValue &value);
    UFUNCTION()
    void UpDown(const FInputActionValue &value);
    UFUNCTION()
    void Roll(const FInputActionValue &value);
};
