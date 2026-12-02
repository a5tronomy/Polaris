#include "PolarisWindDirectionalSource.h"
#include "WindSourceAsset.h"
#include "Components/WindDirectionalSourceComponent.h"
#include "Kismet/KismetMathLibrary.h"

APolarisWindDirectionalSource::APolarisWindDirectionalSource(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {
    this->bEdit = false;
    this->BaseSpeed = 0.00f;
    this->BaseStrength = 0.00f;
    this->bUseSequencer = false;
    this->Seed = 0;
    this->BaseDirection_Y = 0.00f;
    this->BaseDirection_Z = 0.00f;
    this->WindSourceAsset = NULL;
    this->bUseRandom = false;
    this->bUseModerateRandom = false;
    this->WindSpeed_ChangeTime = 0.00f;
    this->WindStrength_ChangeTime = 0.00f;
    this->WindDirection_ChangeTime = 0.00f;
    this->WindDirectionY_ChangeTime = 0.00f;
    this->WindSpeed_ChangeTimeMax = 0.00f;
    this->WindStrength_ChangeTimeMax = 0.00f;
    this->WindDirection_ChangeTimeMax = 0.00f;
    this->WindDirectionY_ChangeTimeMax = 0.00f;
    this->LinkObject = NULL;
    this->Z_IsUpeer = true;
    this->Y_IsUpeer = true;
    PrimaryActorTick.bCanEverTick = true;
}

void APolarisWindDirectionalSource::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    SetActorTickEnabled(true);
    if (UWindDirectionalSourceComponent* Comp = GetComponent())
    {
        Comp->Group = 1;
    }
}

void APolarisWindDirectionalSource::CopyFromWindSourceAsset(bool bApplyActorRotation)
{
    UWindSourceAsset* Asset = WindSourceAsset;
    UWindDirectionalSourceComponent* Comp = GetComponent();
    if (!Asset || !Comp)
    {
        return;
    }
    const FRotator AssetRotation(Asset->Rotation.X, Asset->Rotation.Y, Asset->Rotation.Z);
    if (bApplyActorRotation)
    {
        SetActorRotation(AssetRotation);
    }
    Comp->SetSpeed(Asset->Speed);
    Comp->SetStrength(Asset->Strength);
    Comp->SetMinimumGustAmount(Asset->MinGustAmount);
    Comp->SetMaximumGustAmount(Asset->MaxGustAmount);
    Seed = (int32)Asset->WindRandomSeed;
    WindSpeed_RandomRange = Asset->WindSpeed_RandomRange;
    WindStrength_RandomRange = Asset->WindStrength_RandomRange;
    WindDirectionZ_RandomRange = Asset->WindDirection_RandomRange;
    WindDirectionY_RandomRange = Asset->WindDirectionY_RandomRange;
    WindSpeed_ChangeTime = Asset->WindSpeed_ChangeTime;
    WindStrength_ChangeTime = Asset->WindStrength_ChangeTime;
    WindDirection_ChangeTime = Asset->WindDirection_ChangeTime;
    WindDirectionY_ChangeTime = Asset->WindDirectionY_ChangeTime;
    WindSpeed_ChangeTimeMax = Asset->WindSpeed_ChangeTime_Max;
    WindStrength_ChangeTimeMax = Asset->WindStrength_ChangeTime_Max;
    WindDirection_ChangeTimeMax = Asset->WindDirection_ChangeTime_Max;
    WindDirectionY_ChangeTimeMax = Asset->WindDirectionY_ChangeTime_Max;
    WindSpeed_TargetTimeRange = Asset->WindSpeed_TargetTimeRange;
    WindStrength_TargetTimeRange = Asset->WindSpeed_TargetTimeRange;
    WindDirectionZ_TargetTimeRange = Asset->WindDirectionZ_TargetTimeRange;
    WindDirectionY_TargetTimeRange = Asset->WindDirectionY_TargetTimeRange;
    BaseSpeed = Asset->Speed;
    BaseStrength = Asset->Strength;
    BaseDirection = AssetRotation;
}

void APolarisWindDirectionalSource::BeginPlay()
{
    CopyFromWindSourceAsset(/*bApplyActorRotation*/ true);

    for (int32 k = 0; k < NumRandomSlots; ++k)
    {
        FPolarisWindRandomSlot& Slot = RandomSlots[k];
        Slot.SeedOffset = 10 * k;
        Slot.BaseSeed = Seed + Slot.SeedOffset;
        Slot.Stream.Initialize(Slot.BaseSeed);
    }

    Super::BeginPlay();

    SpeedTimer = StrengthTimer = DirZTimer = 0.f;
    DirZStart = DirZTarget = 0.f;

    if (!bUseModerateRandom)
    {
        WindDirection_ChangeTimeMax = WindDirection_ChangeTime;
        WindSpeed_ChangeTimeMax = WindSpeed_ChangeTime;
        WindStrength_ChangeTimeMax = WindStrength_ChangeTime;
        WindDirectionY_ChangeTimeMax = WindDirectionY_ChangeTime;
    }

    Z_IsUpeer = WindDirectionZ_RandomRange.Y >= 180.0 && WindDirectionZ_RandomRange.X <= 180.0;
    Y_IsUpeer = WindDirectionY_RandomRange.Y >= 180.0 && WindDirectionZ_RandomRange.Y <= 180.0;

    UWindDirectionalSourceComponent* Comp = GetComponent();
    if (bUseRandom && !bUseSequencer && Comp)
    {
        if (WindDirection_ChangeTime > 0.f)
        {
            DirZStart = (float)BaseDirection.Yaw;
            DirZTarget = RandomSlots[DirZTarget_].Stream.FRandRange(WindDirectionZ_RandomRange.X, WindDirectionZ_RandomRange.Y);
            DirZTimer = 0.f;
            DirZInterval = RandomSlots[DirZInterval_].Stream.FRandRange(WindDirection_ChangeTime, WindDirection_ChangeTimeMax);
            DirZDuration = RandomSlots[DirZDuration_].Stream.FRandRange(1.f / 60.f, DirZInterval);
            DirZDuration = RandomSlots[DirZDuration_].Stream.FRandRange(DirZInterval * WindDirectionZ_TargetTimeRange.X,
                DirZInterval * WindDirectionZ_TargetTimeRange.Y);
        }
        if (WindDirectionY_ChangeTime > 0.f)
        {
            DirYStart = (float)BaseDirection.Pitch;
            DirYTarget = RandomSlots[DirYTarget_].Stream.FRandRange(WindDirectionY_RandomRange.X, WindDirectionY_RandomRange.Y);
            DirYTimer = 0.f;
            DirYInterval = RandomSlots[DirYInterval_].Stream.FRandRange(WindDirectionY_ChangeTime, WindDirectionY_ChangeTimeMax);
            DirYDuration = RandomSlots[DirYDuration_].Stream.FRandRange(DirYInterval * WindDirectionY_TargetTimeRange.X,
                DirYInterval * WindDirectionY_TargetTimeRange.Y);
        }
        if (WindStrength_ChangeTime > 0.f)
        {
            StrengthTimer = 0.f;
            StrengthInterval = RandomSlots[StrengthInterval_].Stream.FRandRange(WindStrength_ChangeTime, WindStrength_ChangeTimeMax);
            StrengthStart = Comp->Strength;
            StrengthTarget = RandomSlots[StrengthTarget_].Stream.FRandRange(WindStrength_RandomRange.X, WindStrength_RandomRange.Y);
            StrengthDuration = RandomSlots[StrengthDuration_].Stream.FRandRange(StrengthInterval * WindStrength_TargetTimeRange.X,
                StrengthInterval * WindStrength_TargetTimeRange.Y);
            Comp->SetStrength(StrengthStart);
        }
        if (WindSpeed_ChangeTime > 0.f)
        {
            SpeedTimer = 0.f;
            SpeedInterval = RandomSlots[SpeedInterval_].Stream.FRandRange(WindSpeed_ChangeTime, WindSpeed_ChangeTimeMax);
            SpeedStart = Comp->Speed;
            SpeedTarget = RandomSlots[SpeedTarget_].Stream.FRandRange(WindSpeed_RandomRange.X, WindSpeed_RandomRange.Y);
            SpeedDuration = RandomSlots[SpeedDuration_].Stream.FRandRange(StrengthInterval * WindSpeed_TargetTimeRange.X,
                StrengthInterval * WindSpeed_TargetTimeRange.Y);
            Comp->SetSpeed(SpeedStart);
        }
    }
}

void APolarisWindDirectionalSource::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    UWindDirectionalSourceComponent* Comp = GetComponent();
    if (!Comp)
    {
        return;
    }
    FRotator Rot = GetActorRotation();

    if (!bUseRandom || bUseSequencer)
    {
        Comp->SetStrength(BaseStrength);
        Comp->SetSpeed(BaseSpeed);
        SetActorRotation(BaseDirection);
    }
    else
    {
        if (WindSpeed_ChangeTime > 0.f)
        {
            if (SpeedTimer < SpeedDuration)
            {
                Comp->SetSpeed(SpeedTimer / SpeedDuration * (SpeedTarget - SpeedStart) + SpeedStart);
            }
            SpeedTimer += DeltaSeconds;
            if (SpeedTimer > SpeedInterval)
            {
                SpeedTimer = 0.f;
                SpeedInterval = RandomSlots[SpeedInterval_].Stream.FRandRange(WindSpeed_ChangeTime, WindSpeed_ChangeTimeMax);
                SpeedStart = Comp->Speed;
                SpeedTarget = RandomSlots[SpeedTarget_].Stream.FRandRange(WindSpeed_RandomRange.X, WindSpeed_RandomRange.Y);
                SpeedDuration = RandomSlots[SpeedDuration_].Stream.FRandRange(SpeedInterval * WindSpeed_TargetTimeRange.X,
                    SpeedInterval * WindSpeed_TargetTimeRange.Y);
            }
        }
        if (WindStrength_ChangeTime > 0.f)
        {
            if (StrengthTimer < StrengthDuration)
            {
                Comp->SetStrength(StrengthTimer / StrengthDuration * (StrengthTarget - StrengthStart) + StrengthStart);
            }
            StrengthTimer += DeltaSeconds;
            if (StrengthTimer > StrengthInterval)
            {
                StrengthTimer = 0.f;
                StrengthInterval = RandomSlots[StrengthInterval_].Stream.FRandRange(WindStrength_ChangeTime, WindStrength_ChangeTimeMax);
                StrengthStart = Comp->Strength;
                StrengthTarget = RandomSlots[StrengthTarget_].Stream.FRandRange(WindStrength_RandomRange.X, WindStrength_RandomRange.Y);
                StrengthDuration = RandomSlots[StrengthDuration_].Stream.FRandRange(StrengthInterval * WindStrength_TargetTimeRange.X,
                    StrengthInterval * WindStrength_TargetTimeRange.Y);
            }
        }
        if (WindDirectionY_ChangeTime > 0.f)
        {
            if (DirYDuration >= DirYTimer)
            {
                const float Delta = DirYTarget - DirYStart;
                if (DirYDuration == 0.f)
                {
                    Rot.Pitch += Delta;
                }
                else
                {
                    const double Step = (float)(DeltaSeconds / DirYDuration * Delta);
                    SetActorRotation(UKismetMathLibrary::ComposeRotators(GetActorRotation(), FRotator(Step, 0.0, 0.0)));
                    Rot.Pitch += Step;
                }
            }
            DirYTimer += DeltaSeconds;
            if (DirYTimer > DirYInterval)
            {
                DirYTimer = 0.f;
                DirYStart = (float)GetActorRotation().Pitch;
                if (DirYStart < 0.f && Y_IsUpeer)
                {
                    DirYStart += 360.f;
                }
                DirYTarget = RandomSlots[DirYTarget_].Stream.FRandRange(WindDirectionY_RandomRange.X, WindDirectionY_RandomRange.Y);
                DirYInterval = RandomSlots[DirYInterval_].Stream.FRandRange(WindDirectionY_ChangeTime, WindDirectionY_ChangeTimeMax);
                DirYDuration = RandomSlots[DirYDuration_].Stream.FRandRange(DirYInterval * WindDirectionY_TargetTimeRange.X,
                    DirYInterval * WindDirectionY_TargetTimeRange.Y);
            }
        }
        if (WindDirection_ChangeTime > 0.f)
        {
            const float Timer = DirZTimer;
            if (Timer <= DirZDuration)
            {
                const float Delta = DirZTarget - DirZStart;
                Rot.Yaw += (DirZDuration == 0.f) ? (double)Delta : (double)(float)(DeltaSeconds / DirZDuration * Delta);
            }
            DirZTimer = Timer + DeltaSeconds;
            if (DirZTimer > DirZInterval)
            {
                DirZTimer = 0.f;
                DirZStart = (float)GetActorRotation().Yaw;
                if (DirZStart < 0.f && Z_IsUpeer)
                {
                    DirZStart += 360.f;
                }
                DirZTarget = RandomSlots[DirZTarget_].Stream.FRandRange(WindDirectionZ_RandomRange.X, WindDirectionZ_RandomRange.Y);
                DirZInterval = RandomSlots[DirZInterval_].Stream.FRandRange(WindDirection_ChangeTime, WindDirection_ChangeTimeMax);
                DirZDuration = RandomSlots[DirZDuration_].Stream.FRandRange(DirZInterval * WindDirectionZ_TargetTimeRange.X,
                    DirZInterval * WindDirectionZ_TargetTimeRange.Y);
            }
        }
        SetActorRotation(Rot);
    }

    if (bUseSequencer)
    {
        BaseDirection.Pitch = BaseDirection_Y;
        BaseDirection.Yaw = BaseDirection_Z;
    }
    if (LinkObject)
    {
        LinkObject->SetActorRotation(GetActorRotation());
    }
}

#if WITH_EDITOR
void APolarisWindDirectionalSource::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);

    if (PropertyChangedEvent.GetPropertyName() == GET_MEMBER_NAME_CHECKED(APolarisWindDirectionalSource, WindSourceAsset))
    {
        CopyFromWindSourceAsset(/*bApplyActorRotation*/ false);
    }
}
#endif
