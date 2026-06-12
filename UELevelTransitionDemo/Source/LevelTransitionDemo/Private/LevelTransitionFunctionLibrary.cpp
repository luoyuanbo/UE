#include "LevelTransitionFunctionLibrary.h"

#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "LevelTravelGameInstance.h"

ULevelTravelGameInstance* ULevelTransitionFunctionLibrary::GetLevelTravelGameInstance(
	const UObject* WorldContextObject)
{
	if (!WorldContextObject)
	{
		return nullptr;
	}

	UGameInstance* GI = UGameplayStatics::GetGameInstance(WorldContextObject);
	return Cast<ULevelTravelGameInstance>(GI);
}

void ULevelTransitionFunctionLibrary::EnterGameLevel(const UObject* WorldContextObject)
{
	if (ULevelTravelGameInstance* GI = GetLevelTravelGameInstance(WorldContextObject))
	{
		GI->EnterGameLevel();
	}
}

void ULevelTransitionFunctionLibrary::ExitToHubLevel(const UObject* WorldContextObject)
{
	if (ULevelTravelGameInstance* GI = GetLevelTravelGameInstance(WorldContextObject))
	{
		GI->ExitToHubLevel();
	}
}

void ULevelTransitionFunctionLibrary::TravelToLevel(
	const UObject* WorldContextObject, FName LevelName)
{
	if (ULevelTravelGameInstance* GI = GetLevelTravelGameInstance(WorldContextObject))
	{
		GI->TravelToLevel(LevelName);
	}
}
