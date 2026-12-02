#pragma once
#include "CoreMinimal.h"
#include "BlendShapeParam.generated.h"

class UTexture;

USTRUCT(BlueprintType)
struct FBlendShapeParam {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    FName Name;
    
    UPROPERTY(BlueprintReadWrite, EditAnywhere)
    UTexture* BlendShapeTexture;
    
    POLARIS_API FBlendShapeParam();
};

