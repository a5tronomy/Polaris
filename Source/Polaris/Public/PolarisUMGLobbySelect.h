#pragma once
#include "CoreMinimal.h"
#include "LobbyUserWidget.h"
#include "PolarisUMGLobbySelect.generated.h"

class UUserWidget;

UCLASS(EditInlineNew)
class POLARIS_API UPolarisUMGLobbySelect : public ULobbyUserWidget {
    GENERATED_BODY()
public:
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_SixParams(FOnQuit, bool, isSuccess, const FString&, loungeId, const FString&, loungeUrl, const FString&, loungeName, int32, loungePlatform, int64, LoungeBeginTargetCosmosId);
    
    UPROPERTY(BlueprintAssignable, BlueprintCallable)
    FOnQuit OnQuitSelection;
    
    UPROPERTY(BlueprintReadWrite)
    bool IsLoungeMenu;

    UPROPERTY(BlueprintReadOnly)
    FString BestLobbyId;

    UPROPERTY(BlueprintReadOnly)
    FString BestLobbyUrl;

    UPROPERTY(BlueprintReadOnly)
    FString BestLobbyName;

    UPROPERTY(BlueprintReadOnly)
    int32 BestLobbyPlatform;

    UPROPERTY(BlueprintReadOnly)
    bool IsBestLobbySearchCompleted;

    UPROPERTY(BlueprintReadOnly)
    bool IsEventLobbySearchCompleted;

    UPROPERTY(BlueprintReadOnly)
    bool EnableInput;

    UPROPERTY(Instanced, Transient)
    TArray<UUserWidget*> m_lounge_list_items;

    UPROPERTY(Instanced, Transient)
    UUserWidget* m_event_lounge_info;

    UPROPERTY(Transient)
    int32 m_selected_lounge_item_index;

    UPROPERTY(Instanced, Transient)
    UUserWidget* m_selected_lounge_item;

    UPROPERTY(Transient)
    bool m_is_selected_widgetinfo;

    UPolarisUMGLobbySelect();

    UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
    void StartLobbySelection(bool IsForceBestLounge);
    
    UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
    void RefreshView();
    
    UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
    void OpenLoadingDialog();
    
    UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
    void OnLobbyLoginSuccess();
    
    UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
    void LoginWarpRetry();
    
    UFUNCTION(BlueprintImplementableEvent, BlueprintPure)
    bool IsSelectingFriendLobby();
    
    UFUNCTION(BlueprintCallable, BlueprintImplementableEvent)
    void CloseLoadingDialog();
    
};

