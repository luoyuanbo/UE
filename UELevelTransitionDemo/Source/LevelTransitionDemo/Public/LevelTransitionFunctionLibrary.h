#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "LevelTransitionFunctionLibrary.generated.h"

/**
 * Blueprint 里按钮 / 交互也可直接调用的静态入口。
 */
UCLASS()
class LEVELTRANSITIONDEMO_API ULevelTransitionFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Level Travel", meta = (WorldContext = "WorldContextObject"))
	static void EnterGameLevel(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "Level Travel", meta = (WorldContext = "WorldContextObject"))
	static void ExitToHubLevel(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable, Category = "Level Travel", meta = (WorldContext = "WorldContextObject"))
	static void TravelToLevel(const UObject* WorldContextObject, FName LevelName);

	UFUNCTION(BlueprintPure, Category = "Level Travel", meta = (WorldContext = "WorldContextObject"))
	static ULevelTravelGameInstance* GetLevelTravelGameInstance(const UObject* WorldContextObject);
};
