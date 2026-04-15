#pragma once

#include "CoreMinimal.h"
#include "CommonGameViewportClient.h"
#include "SplitScreenGameViewportClient.generated.h"

/**

*/
UCLASS()
class SPLITSCREEN_API USplitScreenGameViewportClient : public UCommonGameViewportClient
{
	GENERATED_BODY()

public:
	virtual bool InputKey(const FInputKeyEventArgs& EventArgs) override;

	//@Diogo Silva Create a blueprint library for lobby functions it need arises to have more custom general functionality
	UFUNCTION(BlueprintCallable, Category = "Input", meta = (WorldContext = "WorldContextObject"))
	void RestoreOriginalInputDeviceUserMapping();

private:
	void Internal_RestoreOriginalInputDeviceUserMapping();
	TMap<FPlatformUserId, FInputDeviceId> OriginalInputDeviceUserMapping;
};