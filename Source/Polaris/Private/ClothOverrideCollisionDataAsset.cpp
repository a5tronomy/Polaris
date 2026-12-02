#include "ClothOverrideCollisionDataAsset.h"
#include "CatwalkClothInterfaceTypes.h"

UClothOverrideCollisionDataAsset::UClothOverrideCollisionDataAsset() {
}

UCatwalkClothCollisionAsset* UClothOverrideCollisionDataAsset::GetClothOverrideDataAsset(int32 _FighterId) {
    for (const FClothOverrideCollisionDataStruct& Data : CatwalkClothOverrideCollisionDataArray) {
        if (Data.FighterId != _FighterId || Data.CatwalkClothCollisionOverrideAsset.IsNull()) {
            continue;
        }
        UCatwalkClothCollisionAsset* Asset = Data.CatwalkClothCollisionOverrideAsset.LoadSynchronous();
        if (IsValid(Asset)) {
            return Asset;
        }
    }
    return nullptr;
}

FClothOverrideCollisionDataStruct UClothOverrideCollisionDataAsset::GetClothOverrideData(int32 _FighterId) {
    for (const FClothOverrideCollisionDataStruct& Data : CatwalkClothOverrideCollisionDataArray) {
        if (Data.FighterId == _FighterId) {
            return Data;
        }
    }
    return FClothOverrideCollisionDataStruct();
}


