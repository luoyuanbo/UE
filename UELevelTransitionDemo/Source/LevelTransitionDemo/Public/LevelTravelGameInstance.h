#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "LevelTravelGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnLevelTransitionFadeFinished);

/**
 * 跨关卡持久化数据 + 统一关卡切换入口。
 * Project Settings -> Maps & Modes -> Game Instance Class 设为 BP_LevelTravelGameInstance。
 */
UCLASS(Blueprintable)
class LEVELTRANSITIONDEMO_API ULevelTravelGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	/** 主菜单 / 大厅关卡名（不含路径） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Level Travel")
	FName HubLevelName = TEXT("L_Hub");

	/** 游戏关卡名 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Level Travel")
	FName GameLevelName = TEXT("L_Game");

	/** 淡入淡出时长（秒） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Level Travel")
	float FadeDuration = 0.5f;

	/** 是否在切换时显示加载画面 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Level Travel")
	bool bShowLoadingScreen = true;

	/** 跨关卡保留的示例数据 */
	UPROPERTY(BlueprintReadWrite, Category = "Level Travel|Persist")
	int32 PlayerScore = 0;

	UPROPERTY(BlueprintReadWrite, Category = "Level Travel|Persist")
	FString LastVisitedLevel;

	/** 淡入淡出结束（UI 可绑定） */
	UPROPERTY(BlueprintAssignable, Category = "Level Travel")
	FOnLevelTransitionFadeFinished OnFadeOutFinished;

	UFUNCTION(BlueprintCallable, Category = "Level Travel")
	void EnterGameLevel();

	UFUNCTION(BlueprintCallable, Category = "Level Travel")
	void ExitToHubLevel();

	UFUNCTION(BlueprintCallable, Category = "Level Travel")
	void TravelToLevel(FName LevelName, bool bAbsolute = true);

	UFUNCTION(BlueprintCallable, Category = "Level Travel")
	bool IsTransitionInProgress() const { return bTransitionInProgress; }

protected:
	virtual void Init() override;
	virtual void Shutdown() override;

private:
	bool bTransitionInProgress = false;

	void BeginTravel(FName LevelName);
	void ExecuteOpenLevel(FName LevelName);
	void OnPreLoadMap(const FString& MapName);
	void OnPostLoadMap(UWorld* LoadedWorld);

	FDelegateHandle PreLoadMapHandle;
	FDelegateHandle PostLoadMapHandle;
};
