#include "SplitScreenGameViewportClient.h"
#include "GenericPlatform/GenericPlatformInputDeviceMapper.h"

bool USplitScreenGameViewportClient::InputKey(const FInputKeyEventArgs& EventArgs)
{
	FPlatformUserId CurrentPlatformUserId = IPlatformInputDeviceMapper::Get().GetUserForInputDevice(EventArgs.InputDevice);
	if (CurrentPlatformUserId.GetInternalId() != 0)
	{
		OriginalInputDeviceUserMapping.Emplace(CurrentPlatformUserId, EventArgs.InputDevice);
		IPlatformInputDeviceMapper::Get().Internal_ChangeInputDeviceUserMapping(EventArgs.InputDevice, FPlatformUserId::CreateFromInternalId(0), CurrentPlatformUserId);
	}

	Super::InputKey(EventArgs);
	return true;
}

void USplitScreenGameViewportClient::RestoreOriginalInputDeviceUserMapping()
{
	World = UGameViewportClient::GetWorld();
	if (!World) return;

	USplitScreenGameViewportClient* VC = Cast<USplitScreenGameViewportClient>(World->GetGameViewport());
	if (!VC) return;

	VC->Internal_RestoreOriginalInputDeviceUserMapping();
}

void USplitScreenGameViewportClient::Internal_RestoreOriginalInputDeviceUserMapping()
{
	for (auto& Mapping : OriginalInputDeviceUserMapping)
	{
		IPlatformInputDeviceMapper::Get().Internal_ChangeInputDeviceUserMapping(Mapping.Value, Mapping.Key, FPlatformUserId::CreateFromInternalId(0));
	}
}