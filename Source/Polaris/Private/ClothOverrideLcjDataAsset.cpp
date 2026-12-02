#include "ClothOverrideLcjDataAsset.h"
#include "CatwalkClothLcjOverrideAsset.h"

UClothOverrideLcjDataAsset::UClothOverrideLcjDataAsset() {
}

UCatwalkClothLcjOverrideAsset* UClothOverrideLcjDataAsset::GetClothOverrideDataAsset(int32 _FighterId) {
    for (const FClothOverrideLcjDataStruct& Data : CatwalkClothOverrideLcjDataArray) {
        if (Data.FighterId != _FighterId || Data.CatwalkClothLcjOverrideAsset.IsNull()) {
            continue;
        }
        UCatwalkClothLcjOverrideAsset* Asset = Data.CatwalkClothLcjOverrideAsset.LoadSynchronous();
        if (IsValid(Asset)) {
            return Asset;
        }
    }
    return nullptr;
}

FClothOverrideLcjDataStruct UClothOverrideLcjDataAsset::GetClothOverrideData(int32 _FighterId) {
    for (const FClothOverrideLcjDataStruct& Data : CatwalkClothOverrideLcjDataArray) {
        if (Data.FighterId == _FighterId) {
            return Data;
        }
    }
    return FClothOverrideLcjDataStruct();
}


