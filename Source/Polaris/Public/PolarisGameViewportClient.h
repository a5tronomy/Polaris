#pragma once
#include "CoreMinimal.h"
#include "RHIDefinitions.h"
#include "Engine/EngineTypes.h"
#include "Engine/GameViewportClient.h"
#include "PolarisGameViewportClient.generated.h"

class UPrimitiveComponent;
class UTextureRenderTarget2D;

UCLASS(NonTransient)
class POLARIS_API UPolarisGameViewportClient : public UGameViewportClient {
    GENERATED_BODY()
public:
private:
    UPROPERTY()
    TMap<UTextureRenderTarget2D*, TEnumAsByte<ESceneCaptureSource>> m_capture_viewport_data;
    
    UPROPERTY(Export)
    TArray<TWeakObjectPtr<UPrimitiveComponent>> m_show_only_components;
    
public:
    UPolarisGameViewportClient();

    virtual void FinalizeViews(FSceneViewFamily* ViewFamily, const TMap<ULocalPlayer*, FSceneView*>& PlayerViewMap) override;
    virtual void DetachViewportClient() override;

    void AddCaptureViewport(UTextureRenderTarget2D* RenderTarget, ESceneCaptureSource Source);
    void RemoveCaptureViewport(UTextureRenderTarget2D* RenderTarget);

    void AddShowOnlyComponent(UPrimitiveComponent* Component);
    void ClearShowOnlyComponents();
};

