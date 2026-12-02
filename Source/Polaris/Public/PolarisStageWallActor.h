#pragma once
#include "CoreMinimal.h"
#include "PolarisStageGroundActor.h"
#include "PolarisStageWallActor.generated.h"

UENUM(meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EPolarisWallAttribute : int32
{
    None = 0 UMETA(Hidden),

    /** Enables a wall to take damage, required by "Balcony", "WallBlast", "WallBound" and "Is Durable" */
    Breakable = 0x1,

    /** Balcony Break, equires Breakable */
    Balcony = 0x4,

    /** If hit by a heavy move, plays the wall's OnHitS event, even if the wall doesn't break */
    StrongHitReaction = 0x20,

    /** Wall keeps collision after breaking and can be broken again, used by bound and blast walls */
    StaysSolidAfterBreak = 0x800,

    /** If hit by a heavy move, plays a stage effect on the character's body */
    BodyEffect = 0x4000,

    /** Honestly? No clue what this does lol, Is Durable is used for a Hard Wall Break usually */
    HardWallMarker = 0x8000 UMETA(Hidden),

    /** Wall blast, requires "Breakable" and "StaysSolidAfterBreak". Does nothing on a balcony */
    WallBlast = 0x10000,

    /** Wall bound, requires "Breakable" and "StaysSolidAfterBreak". Does nothing on a balcony */
    WallBound = 0x20000,
};

UCLASS()
class POLARIS_API APolarisStageWallActor : public APolarisStageGroundActor {
    GENERATED_BODY()
public:

    UPROPERTY(BlueprintReadWrite, EditAnywhere, meta = (Bitmask, BitmaskEnum = "/Script/Polaris.EPolarisWallAttribute"))
    int32 WallAttribute;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    bool IsNoBreak;

    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    int32 DisableCollisionFaceFlags;

    APolarisStageWallActor(const FObjectInitializer& ObjectInitializer);

#if WITH_EDITOR
    virtual void CheckForErrors() override;
#endif

};
