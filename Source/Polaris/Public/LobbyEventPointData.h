#pragma once
#include "CoreMinimal.h"
#include "LobbyEventPointData.generated.h"

USTRUCT(BlueprintType)
struct FLobbyEventPointData {
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadOnly)
    FString _lobbyLeaderboardId;
    
    UPROPERTY(BlueprintReadOnly)
    FString _charaId;
    
    UPROPERTY(BlueprintReadOnly)
    int32 _eventPoint;
    
    UPROPERTY(BlueprintReadOnly)
    int32 _leaderboardType;
    
    UPROPERTY(BlueprintReadOnly)
    FString _leaderboardName;
    
    UPROPERTY(BlueprintReadOnly)
    FString _leaderboardComment;
    
    POLARIS_API FLobbyEventPointData();
};

