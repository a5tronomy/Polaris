#include "PolarisStageGroundActor.h"
#include "Components/BoxComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#if WITH_EDITOR
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "PolarisStageFloorBreakActor.h"
#include "PolarisStageWallBreakActor.h"
#include "PolarisStageWallBreakBalconyActor.h"
#endif

APolarisStageGroundActor::APolarisStageGroundActor(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {
    this->bCanBeInCluster = false;
    this->HitCollision = CreateDefaultSubobject<USphereComponent>(TEXT("HitCollision"));
    this->State = EStageGimmickState::Init;
    this->SetNo = 0;
    this->FloorNo = 0;
    this->RelatedStageSequenceId = 0;
    this->RelatedStageLightType = EStageLightType::Term;
    this->IsNextStageSequence = false;
    this->TKCollisionEnable = false;
    this->WallDamageId = 0;
    this->TotalDamage = 0;
    this->IsDurable = false;
    this->DestructLevel = 0;
    this->HitInterval = 30;
    this->DecalRegionW = 0.00f;
    this->HitDecal = NULL;
    this->HitDecal2 = NULL;
    this->HitDecal3 = NULL;
    this->BreakDecal = NULL;
    this->BreakDecal2 = NULL;
    this->BreakDecal3 = NULL;
    this->BreakDecal_Crack = NULL;
    this->BalconyMidResetPoint = NULL;
    this->BreakSound = NULL;
    this->HitCollision->SetupAttachment(RootComponent);
    this->PrimaryActorTick.bCanEverTick = true;
    UStaticMeshComponent* MeshComponent = GetStaticMeshComponent();
    MeshComponent->SetHiddenInGame(true);
    static ConstructorHelpers::FObjectFinder<UStaticMesh> CommonBox(TEXT("/Game/Stage/Common/Component/SM_CommonBox.SM_CommonBox"));
    MeshComponent->SetStaticMesh(CommonBox.Object);
}

namespace PolarisStageGround
{
    static bool CompareTKCollisionNames(const UBoxComponent& A, const UBoxComponent& B)
    {
        const FString NameA = A.GetName();
        const FString NameB = B.GetName();
        const FString LastA = NameA.Right(1);
        const FString LastB = NameB.Right(1);
        const bool bNumericA = LastA.IsNumeric();
        const bool bNumericB = LastB.IsNumeric();
        if (bNumericA && bNumericB)
        {
            return FCString::Atoi(*LastA) < FCString::Atoi(*LastB);
        }
        if (!bNumericA && bNumericB)
        {
            return true;
        }
        return NameA < NameB;
    }

#if WITH_EDITOR
    static void ApplyEditorCollisionMaterial(APolarisStageGroundActor& Actor)
    {
        UWorld* World = Actor.GetWorld();
        UStaticMeshComponent* MeshComponent = Actor.GetStaticMeshComponent();
        if (!MeshComponent || (World && World->IsGameWorld()))
        {
            return;
        }

        static const TSoftObjectPtr<UMaterialInterface> CollisionPath(FSoftObjectPath(TEXT("/Game/Stage/Common/Component/M_Collision.M_Collision")));
        static const TSoftObjectPtr<UMaterialInterface> BreakablePath(FSoftObjectPath(TEXT("/Game/Stage/Common/Component/M_CollisionBreakable.M_CollisionBreakable")));
        UMaterialInterface* Collision = CollisionPath.LoadSynchronous();
        UMaterialInterface* Breakable = BreakablePath.LoadSynchronous();

        const bool bBreakable = Actor.IsA<APolarisStageFloorBreakActor>()
            || Actor.IsA<APolarisStageWallBreakActor>()
            || Actor.IsA<APolarisStageWallBreakBalconyActor>();
        UMaterialInterface* Desired = bBreakable ? Breakable : Collision;
        if (!Desired)
        {
            return;
        }

        for (int32 Slot = 0; Slot < MeshComponent->GetNumMaterials(); ++Slot)
        {
            UMaterialInterface* Current = MeshComponent->OverrideMaterials.IsValidIndex(Slot) ? MeshComponent->OverrideMaterials[Slot].Get() : nullptr;
            const bool bReplaceable = !Current || Current == Collision || Current == Breakable;
            if (bReplaceable && Current != Desired)
            {
                MeshComponent->SetMaterial(Slot, Desired);
            }
        }
    }
#endif
}

void APolarisStageGroundActor::OnConstruction(const FTransform& Transform) {
    Super::OnConstruction(Transform);
    ExtraTKCollisions.Reset();
    TArray<UBoxComponent*> Boxes;
    GetComponents<UBoxComponent>(Boxes);
    Boxes.Sort(&PolarisStageGround::CompareTKCollisionNames);
    for (UBoxComponent* Box : Boxes) {
        if (Box) {
            ExtraTKCollisions.Add(Box);
        }
    }

#if WITH_EDITOR
    PolarisStageGround::ApplyEditorCollisionMaterial(*this);
#endif
}

void APolarisStageGroundActor::UpdateStageSequenceVisibility(int32 StageSequenceId, bool is_hidden, bool is_update_gimmick) {
}

void APolarisStageGroundActor::SetVisible(bool Status) {
}

void APolarisStageGroundActor::SetCollisionEnable(bool Status) {
}

void APolarisStageGroundActor::OnStopBehavior() {
}

void APolarisStageGroundActor::OnReset() {
}

void APolarisStageGroundActor::OnInit() {
}

void APolarisStageGroundActor::OnHitS(const FVector& hit_pos, float Damage) {
}

void APolarisStageGroundActor::onHit(const FVector& hit_pos, float Damage) {
}

void APolarisStageGroundActor::OnFracture() {
}

void APolarisStageGroundActor::OnDamageBreakable(const FVector& hit_pos, float Damage, float total_damage) {
}

void APolarisStageGroundActor::OnBreak(const FVector& hit_pos, float Damage, float total_damage) {
}

bool APolarisStageGroundActor::IsWall() const {
    return false;
}

bool APolarisStageGroundActor::IsBreakable() const {
    return false;
}

int32 APolarisStageGroundActor::GetWallDamageId() const {
    return 0;
}

int32 APolarisStageGroundActor::GetMaxHitPoint() const {
    return 0;
}

int32 APolarisStageGroundActor::GetHitPoint() const {
    return 0;
}

int32 APolarisStageGroundActor::GetDestructLevel() const {
    return 0;
}

void APolarisStageGroundActor::ChangeDestructLevel(int32 Level, EStageBreakType stageBreakType) {
}


