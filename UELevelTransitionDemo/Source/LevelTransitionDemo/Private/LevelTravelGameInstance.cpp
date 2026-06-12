#include "LevelTravelGameInstance.h"

#include "Engine/Engine.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void ULevelTravelGameInstance::Init()
{
	Super::Init();

	PreLoadMapHandle = FCoreUObjectDelegates::PreLoadMap.AddUObject(
		this, &ULevelTravelGameInstance::OnPreLoadMap);
	PostLoadMapHandle = FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(
		this, &ULevelTravelGameInstance::OnPostLoadMap);
}

void ULevelTravelGameInstance::Shutdown()
{
	FCoreUObjectDelegates::PreLoadMap.Remove(PreLoadMapHandle);
	FCoreUObjectDelegates::PostLoadMapWithWorld.Remove(PostLoadMapHandle);
	Super::Shutdown();
}

void ULevelTravelGameInstance::EnterGameLevel()
{
	TravelToLevel(GameLevelName);
}

void ULevelTravelGameInstance::ExitToHubLevel()
{
	TravelToLevel(HubLevelName);
}

void ULevelTravelGameInstance::TravelToLevel(FName LevelName, bool bAbsolute /*= true*/)
{
	if (LevelName.IsNone() || bTransitionInProgress)
	{
		return;
	}

	if (UWorld* World = GetWorld())
	{
		const FString CurrentMap = UGameplayStatics::GetCurrentLevelName(World, true);
		if (CurrentMap.Equals(LevelName.ToString(), ESearchCase::IgnoreCase))
		{
			return;
		}
	}

	BeginTravel(LevelName);
}

void ULevelTravelGameInstance::BeginTravel(FName LevelName)
{
	bTransitionInProgress = true;
	LastVisitedLevel = LevelName.ToString();

	// 若有 UMG 淡入淡出，在 BP 子类里先播 FadeOut，完成后调用 ExecuteOpenLevel。
	// 无 UI 时直接切关。
	if (FadeDuration <= 0.f)
	{
		ExecuteOpenLevel(LevelName);
		return;
	}

	ExecuteOpenLevel(LevelName);
}

void ULevelTravelGameInstance::ExecuteOpenLevel(FName LevelName)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		bTransitionInProgress = false;
		return;
	}

	const FString Options = TEXT("?listen");
	UGameplayStatics::OpenLevel(World, LevelName, true, Options);
}

void ULevelTravelGameInstance::OnPreLoadMap(const FString& MapName)
{
	if (bShowLoadingScreen && GEngine)
	{
		GEngine->AddOnScreenDebugMessage(
			-1, 2.f, FColor::Yellow,
			FString::Printf(TEXT("Loading: %s"), *MapName));
	}
}

void ULevelTravelGameInstance::OnPostLoadMap(UWorld* LoadedWorld)
{
	bTransitionInProgress = false;

	if (LoadedWorld && GEngine)
	{
		const FString MapName = LoadedWorld->GetMapName();
		GEngine->AddOnScreenDebugMessage(
			-1, 3.f, FColor::Green,
			FString::Printf(TEXT("Entered: %s"), *MapName));
	}

	OnFadeOutFinished.Broadcast();
}
