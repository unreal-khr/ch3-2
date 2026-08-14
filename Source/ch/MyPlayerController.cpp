#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "UObject/ConstructorHelpers.h"

AMyPlayerController::AMyPlayerController()
    : IMC_Pawn(nullptr), IA_Move(nullptr), IA_Look(nullptr), IA_UpDown(nullptr),
      IA_Roll(nullptr)
{
    static ConstructorHelpers::FObjectFinder<UInputMappingContext> IMCFinder(
        TEXT("/Game/Inputs/IMC_Pawn.IMC_Pawn"));
    if (IMCFinder.Succeeded())
    {
        IMC_Pawn = IMCFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UInputAction> MoveFinder(
        TEXT("/Game/Inputs/IA_Move.IA_Move"));
    if (MoveFinder.Succeeded())
    {
        IA_Move = MoveFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UInputAction> LookFinder(
        TEXT("/Game/Inputs/IA_Look.IA_Look"));
    if (LookFinder.Succeeded())
    {
        IA_Look = LookFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UInputAction> UpDownFinder(
        TEXT("/Game/Inputs/IA_UpDown.IA_UpDown"));
    if (UpDownFinder.Succeeded())
    {
        IA_UpDown = UpDownFinder.Object;
    }

    static ConstructorHelpers::FObjectFinder<UInputAction> RollFinder(
        TEXT("/Game/Inputs/IA_Roll.IA_Roll"));
    if (RollFinder.Succeeded())
    {
        IA_Roll = RollFinder.Object;
    }
}

void AMyPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (ULocalPlayer *LocalPlayer = GetLocalPlayer())
    {
        if (UEnhancedInputLocalPlayerSubsystem *Subsystem =
                LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
        {
            if (IMC_Pawn)
            {
                Subsystem->AddMappingContext(IMC_Pawn, 0);
            }
        }
    }
}