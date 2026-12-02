#pragma once
#include "CoreMinimal.h"
#include "LobbyOptionData.generated.h"

USTRUCT(BlueprintType)
struct FLobbyOptionData {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadOnly)
    FString m_option_key;
    
    UPROPERTY(BlueprintReadOnly)
    FString m_option_value;
    
    POLARIS_API FLobbyOptionData();
};

