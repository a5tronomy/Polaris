#include "PolarisStageWallActor.h"

#if WITH_EDITOR
#include "Logging/MessageLog.h"
#include "Logging/TokenizedMessage.h"
#include "Misc/UObjectToken.h"
#endif

#define LOCTEXT_NAMESPACE "PolarisStageWallActor"

APolarisStageWallActor::APolarisStageWallActor(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {
    this->WallAttribute = 0;
    this->IsNoBreak = false;
    this->DisableCollisionFaceFlags = 0;
}

#if WITH_EDITOR
void APolarisStageWallActor::CheckForErrors()
{
    Super::CheckForErrors();

    auto HasFlag = [this](EPolarisWallAttribute Flag)
    {
        return (WallAttribute & static_cast<int32>(Flag)) != 0;
    };

    auto Warn = [this](const FText& Message)
    {
        FMessageLog("MapCheck").Warning()
            ->AddToken(FUObjectToken::Create(this))
            ->AddToken(FTextToken::Create(Message));
    };

    const bool bBreakable = HasFlag(EPolarisWallAttribute::Breakable);
    const bool bStaysSolid = HasFlag(EPolarisWallAttribute::StaysSolidAfterBreak);

    if (!bBreakable)
    {
        if (HasFlag(EPolarisWallAttribute::Balcony))
        {
            Warn(LOCTEXT("BalconyNotBreakable", "\"Balcony\" is set but \"Breakable\" isn't, check WallAttribute property. The wall never takes damage, so it never breaks as a balcony."));
        }
        if (HasFlag(EPolarisWallAttribute::WallBound))
        {
            Warn(LOCTEXT("BoundNotBreakable", "\"WallBound\" is set but \"Breakable\" isn't, check WallAttribute property. The wall never takes damage, so it never breaks as a wall bound."));
        }
        if (HasFlag(EPolarisWallAttribute::WallBlast))
        {
            Warn(LOCTEXT("BlastNotBreakable", "\"WallBlast\" is set but \"Breakable\" isn't, check WallAttribute property. The wall never takes damage, so it never breaks as a wall blast."));
        }
        if (IsDurable)
        {
            Warn(LOCTEXT("DurableNotBreakable", "\"Is Durable\" is set but \"Breakable\" isn't, check WallAttribute property. The wall never takes damage, so Is Durable does nothing."));
        }
    }

    if (!bStaysSolid && !HasFlag(EPolarisWallAttribute::Balcony))
    {
        if (HasFlag(EPolarisWallAttribute::WallBound))
        {
            Warn(LOCTEXT("BoundNotSolid", "\"WallBound\" is set without \"StaysSolidAfterBreak\", check WallAttribute property. The wall loses its collision after the first break, so later bounds go through it. Every stock wall-bound wall has both."));
        }
        if (HasFlag(EPolarisWallAttribute::WallBlast))
        {
            Warn(LOCTEXT("BlastNotSolid", "\"WallBlast\" is set without \"StaysSolidAfterBreak\", check WallAttribute property. The wall loses its collision after the first break, so later blasts go through it. Every stock wall-blast wall has both."));
        }
    }
}
#endif

#undef LOCTEXT_NAMESPACE
