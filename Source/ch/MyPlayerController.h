#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class CH_API AMyPlayerController : public APlayerController
{
    GENERATED_BODY()

  public:
    AMyPlayerController();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputMappingContext *IMC_Pawn;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction *IA_Move;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction *IA_Look;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction *IA_UpDown;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
    UInputAction *IA_Roll;

    virtual void BeginPlay() override;
};

