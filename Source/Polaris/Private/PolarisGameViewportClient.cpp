#include "PolarisGameViewportClient.h"
#include "Components/PrimitiveComponent.h"
#include "Engine/TextureRenderTarget2D.h"
#include "SceneView.h"
#include "TextureResource.h"

UPolarisGameViewportClient::UPolarisGameViewportClient() {
}

void UPolarisGameViewportClient::FinalizeViews(FSceneViewFamily* ViewFamily, const TMap<ULocalPlayer*, FSceneView*>& PlayerViewMap) {
    Super::FinalizeViews(ViewFamily, PlayerViewMap);

    if (m_show_only_components.Num() > 0) {
        for (const TPair<ULocalPlayer*, FSceneView*>& PlayerView : PlayerViewMap) {
            TSet<FPrimitiveComponentId>& ShowOnlyPrimitives = PlayerView.Value->ShowOnlyPrimitives.Emplace();
            for (const TWeakObjectPtr<UPrimitiveComponent>& Component : m_show_only_components) {
                if (Component.IsValid()) {
                    ShowOnlyPrimitives.Add(Component->ComponentId);
                }
            }
        }
    }

    for (const TPair<UTextureRenderTarget2D*, TEnumAsByte<ESceneCaptureSource>>& Capture : m_capture_viewport_data) {
        const FRenderTarget* RenderTarget = Capture.Key ? Capture.Key->GameThread_GetRenderTargetResource() : nullptr;
        if (RenderTarget) {
            ViewFamily->CaptureRequests.Add({ RenderTarget, Capture.Value.GetValue() });
        }
    }
}

void UPolarisGameViewportClient::DetachViewportClient() {
    m_capture_viewport_data.Empty();
    Super::DetachViewportClient();
}

void UPolarisGameViewportClient::AddCaptureViewport(UTextureRenderTarget2D* RenderTarget, ESceneCaptureSource Source) {
    m_capture_viewport_data.Add(RenderTarget, Source);
}

void UPolarisGameViewportClient::RemoveCaptureViewport(UTextureRenderTarget2D* RenderTarget) {
    m_capture_viewport_data.Remove(RenderTarget);
}

void UPolarisGameViewportClient::AddShowOnlyComponent(UPrimitiveComponent* Component) {
    if (Component) {
        m_show_only_components.Add(Component);
    }
}

void UPolarisGameViewportClient::ClearShowOnlyComponents() {
    m_show_only_components.Empty();
}
