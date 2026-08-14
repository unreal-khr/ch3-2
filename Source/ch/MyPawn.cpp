#include "MyPawn.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "MyPlayerController.h"

AMyPawn::AMyPawn()
{
    CapsuleComp =
        CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuleComp"));
    SetRootComponent(CapsuleComp);

    SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(
        TEXT("SkeletalMeshComp"));
    SkeletalMeshComp->SetupAttachment(CapsuleComp);

    SpringArmComp =
        CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
    SpringArmComp->SetupAttachment(CapsuleComp);
    SpringArmComp->TargetArmLength = 300.0f;
    SpringArmComp->bUsePawnControlRotation = false;

    CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("CameraComp"));
    CameraComp->SetupAttachment(SpringArmComp);
    CameraComp->bUsePawnControlRotation = false;

    MoveSpeed = 2000.0f;
    LookSpeed = 100.0f;
    RollSpeed = 100.0f;
    FallSpeed = 0.0f;
    bIsGround = true;
    Gravity = -980.0f;
    UpThrust = 1500.0f;
    AirControlRatio = 0.4f;

    PrimaryActorTick.bCanEverTick = true;

    UE_LOG(LogTemp, Log, TEXT("폰이 생성되었습니다."))
}

void AMyPawn::BeginPlay()
{
    Super::BeginPlay();
}

void AMyPawn::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    const float HalfHeight = CapsuleComp->GetScaledCapsuleHalfHeight();
    const FVector TraceStart = GetActorLocation();
    const FVector TraceEnd = TraceStart - FVector(0.0f, 0.0f, HalfHeight + 10.0f);

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(this);

    FHitResult HitResult;
    bIsGround = GetWorld()->LineTraceSingleByChannel(
        HitResult, TraceStart, TraceEnd, ECC_Visibility, QueryParams);

    if (bIsGround)
    {
        if (FallSpeed < 0.0f)
        {
            FallSpeed = 0.0f;
        }
    }
    else
    {
        FallSpeed += Gravity * DeltaTime;
    }

    AddActorWorldOffset(FVector(0.0f, 0.0f, FallSpeed * DeltaTime), true);
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent *PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    UE_LOG(LogTemp, Log, TEXT("인풋이들어옵니다"));

    if (UEnhancedInputComponent *EnhancedInput =
            Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (AMyPlayerController *PlayerController =
                Cast<AMyPlayerController>(GetController()))
        {
            if (PlayerController->IA_Move)
            {
                EnhancedInput->BindAction(PlayerController->IA_Move,
                                          ETriggerEvent::Triggered, this,
                                          &AMyPawn::Move);
                UE_LOG(LogTemp, Log, TEXT("IA_Move 바인딩 성공"));
            }
            if (PlayerController->IA_Look)
            {
                EnhancedInput->BindAction(PlayerController->IA_Look,
                                          ETriggerEvent::Triggered, this,
                                          &AMyPawn::Look);
                UE_LOG(LogTemp, Log, TEXT("IA_Look 바인딩 성공"));
            }
            if (PlayerController->IA_UpDown)
            {
                EnhancedInput->BindAction(PlayerController->IA_UpDown,
                                          ETriggerEvent::Triggered, this,
                                          &AMyPawn::UpDown);
                UE_LOG(LogTemp, Log, TEXT("IA_UpDown 바인딩 성공"));
            }
            if (PlayerController->IA_Roll)
            {
                EnhancedInput->BindAction(PlayerController->IA_Roll,
                                          ETriggerEvent::Triggered, this,
                                          &AMyPawn::Roll);
            }
        }
    }
}

void AMyPawn::Move(const FInputActionValue &value)
{
    if (!Controller)
        return;

    const FVector2D MoveInput = value.Get<FVector2D>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    const float CurrentMoveSpeed =
        bIsGround ? MoveSpeed : MoveSpeed * AirControlRatio;

    const FVector LocalDir = FVector::ForwardVector * MoveInput.X +
                              FVector::RightVector * MoveInput.Y;
    const FVector WorldDir = GetActorRotation().RotateVector(LocalDir);

    const FVector HorizontalOffset =
        FVector(WorldDir.X, WorldDir.Y, 0.0f) * CurrentMoveSpeed * DeltaTime;
    AddActorWorldOffset(HorizontalOffset, true);

    FallSpeed += WorldDir.Z * MoveSpeed * DeltaTime;
}

void AMyPawn::Look(const FInputActionValue &value)
{
    const FVector2D LookInput = value.Get<FVector2D>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    const float Yaw = LookInput.X * LookSpeed * DeltaTime;
    const float Pitch = LookInput.Y * LookSpeed * DeltaTime;

    AddActorLocalRotation(FRotator(Pitch, Yaw, 0.0f), true);
}

void AMyPawn::UpDown(const FInputActionValue &value)
{
    if (!Controller)
        return;

    const float UpDownInput = value.Get<float>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    FallSpeed += UpDownInput * UpThrust * DeltaTime;
}

void AMyPawn::Roll(const FInputActionValue &value)
{
    if (!Controller)
        return;

    const float RollInput = value.Get<float>();
    const float DeltaTime = GetWorld()->GetDeltaSeconds();

    const float RollDelta = RollInput * RollSpeed * DeltaTime;

    AddActorLocalRotation(FRotator(0.0f, 0.0f, RollDelta), true);
}