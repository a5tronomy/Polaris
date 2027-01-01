#include "PolarisSceneColorCaptureComponent.h"
#include "Engine/Engine.h"
#include "PolarisGameViewportClient.h"

static UPolarisGameViewportClient* GetPolarisViewportClient(const UActorComponent* Component) {
    return Cast<UPolarisGameViewportClient>(GEngine->GameViewportForWorld(Component->GetWorld()));
}

UPolarisSceneColorCaptureComponent::UPolarisSceneColorCaptureComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {
    this->TextureTarget = NULL;
    this->CaptureSource = SCS_SceneColorHDR;
    this->bIsCapturing = false;
}

void UPolarisSceneColorCaptureComponent::BeginPlay() {
    Super::BeginPlay();
    BeginCapture();
}

void UPolarisSceneColorCaptureComponent::EndPlay(const EEndPlayReason::Type EndPlayReason) {
    EndCapture();
    Super::EndPlay(EndPlayReason);
}

void UPolarisSceneColorCaptureComponent::ShowOnlyComponent(UPrimitiveComponent* InComponent) {
    if (UPolarisGameViewportClient* ViewportClient = GetPolarisViewportClient(this)) {
        ViewportClient->AddShowOnlyComponent(InComponent);
    }
}

void UPolarisSceneColorCaptureComponent::EndCapture() {
    if (!bIsCapturing) {
        return;
    }

    if (UPolarisGameViewportClient* ViewportClient = GetPolarisViewportClient(this)) {
        ViewportClient->RemoveCaptureViewport(TextureTarget);
    }
    bIsCapturing = false;
}

void UPolarisSceneColorCaptureComponent::ClearShowOnlyComponent() {
    if (UPolarisGameViewportClient* ViewportClient = GetPolarisViewportClient(this)) {
        ViewportClient->ClearShowOnlyComponents();
    }
}

void UPolarisSceneColorCaptureComponent::BeginCapture() {
    EndCapture();

    if (!TextureTarget) {
        return;
    }

    if (UPolarisGameViewportClient* ViewportClient = GetPolarisViewportClient(this)) {
        ViewportClient->AddCaptureViewport(TextureTarget, CaptureSource);
        bIsCapturing = true;
    }
}
