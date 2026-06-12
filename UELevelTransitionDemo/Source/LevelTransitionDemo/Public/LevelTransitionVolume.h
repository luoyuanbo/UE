#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelTransitionVolume.generated.h"

class UBoxComponent;

UENUM(BlueprintType)
enum class ELevelTransitionTarget : uint8
{
	Hub     UMETA(DisplayName = "返回大厅"),
	Game    UMETA(DisplayName = "进入游戏关"),
	Custom  UMETA(DisplayName = "自定义关卡名")
};

/**
 * 玩家进入触发盒后切换关卡。
 * 拖入场景：Hub 里放一个 Target=Game，Game 里放一个 Target=Hub。
 */
UCLASS(Blueprintable)
class LEVELTRANSITIONDEMO_API ALevelTransitionVolume : public AActor
{
	GENERATED_BODY()

public:
	ALevelTransitionVolume();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Transition")
	TObjectPtr<UBoxComponent> TriggerBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transition")
	ELevelTransitionTarget Target = ELevelTransitionTarget::Game;

	/** Target=Custom 时使用 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transition",
		meta = (EditCondition = "Target == ELevelTransitionTarget::Custom"))
	FName CustomLevelName;

	/** 仅 Pawn 带此 Tag 时触发（留空则任意 Pawn） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transition")
	FName RequiredActorTag = TEXT("Player");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Transition")
	bool bOnlyPlayerControlled = true;

protected:
	UFUNCTION()
	void OnTriggerOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	void PerformTransition(AActor* InstigatorActor);
};
