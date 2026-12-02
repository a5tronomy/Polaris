#pragma once
#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "UObject/NoExportTypes.h"
#include "Engine/WindDirectionalSource.h"
#include "PolarisWindDirectionalSource.generated.h"

class AActor;
class UWindSourceAsset;

UCLASS()
class POLARIS_API APolarisWindDirectionalSource : public AWindDirectionalSource {
    GENERATED_BODY()
public:
    UPROPERTY(EditAnywhere, Transient)
    bool bEdit;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    float BaseSpeed;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    float BaseStrength;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    FRotator BaseDirection;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    bool bUseSequencer;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    int32 Seed;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    float BaseDirection_Y;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    float BaseDirection_Z;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    UWindSourceAsset* WindSourceAsset;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere, Interp)
    bool bUseRandom;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    bool bUseModerateRandom;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindSpeed_ChangeTime;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindStrength_ChangeTime;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindDirection_ChangeTime;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindDirectionY_ChangeTime;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindSpeed_ChangeTimeMax;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindStrength_ChangeTimeMax;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindDirection_ChangeTimeMax;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    float WindDirectionY_ChangeTimeMax;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FVector2D WindSpeed_RandomRange;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FVector2D WindStrength_RandomRange;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FVector2D WindDirectionZ_RandomRange;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    FVector2D WindDirectionY_RandomRange;
    
    UPROPERTY(EditAnywhere)
    FVector2D WindSpeed_TargetTimeRange;
    
    UPROPERTY(EditAnywhere)
    FVector2D WindDirectionZ_TargetTimeRange;
    
    UPROPERTY(EditAnywhere)
    FVector2D WindDirectionY_TargetTimeRange;
    
    UPROPERTY(EditAnywhere)
    FVector2D WindStrength_TargetTimeRange;
    
    UPROPERTY(EditAnywhere)
    AActor* LinkObject;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    bool Z_IsUpeer;
    
    UPROPERTY(BlueprintReadOnly, EditAnywhere)
    bool Y_IsUpeer;
    
    APolarisWindDirectionalSource(const FObjectInitializer& ObjectInitializer);

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void OnConstruction(const FTransform& Transform) override;
#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
    void CopyFromWindSourceAsset(bool bApplyActorRotation);

    struct FPolarisWindRandomSlot
    {
        FRandomStream Stream;
        int32 BaseSeed = 0;
        int32 SeedOffset = 0;
        int32 Unused = 0;
    };
    enum ERandomSlot { DirZTarget_, DirZInterval_, DirZDuration_, DirYTarget_, DirYInterval_, StrengthInterval_,
        StrengthTarget_, DirYDuration_, StrengthDuration_, SpeedInterval_, SpeedTarget_, SpeedDuration_, NumRandomSlots };

    float SpeedTimer = 0.f;
    float StrengthTimer = 0.f;
    float DirZTimer = 0.f;
    float DirYTimer = 0.f;
    float DirZStart = 0.f;
    float DirZTarget = 0.f;
    float DirYStart = 0.f;
    float DirYTarget = 0.f;
    float SpeedStart = 0.f;
    float SpeedTarget = 0.f;
    float DirZDuration = 0.f;
    float DirYDuration = 0.f;
    float SpeedDuration = 0.f;
    float StrengthStart = 0.f;
    float StrengthTarget = 0.f;
    float StrengthDuration = 0.f;
    float DirZInterval = 1.f;
    float DirYInterval = 1.f;
    float SpeedInterval = 1.f;
    float StrengthInterval = 1.f;
    FPolarisWindRandomSlot RandomSlots[NumRandomSlots];
};

