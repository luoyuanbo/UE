#include "LevelTransitionVolume.h"

#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"
#include "LevelTravelGameInstance.h"

ALevelTransitionVolume::ALevelTransitionVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	SetRootComponent(TriggerBox);
	TriggerBox->SetBoxExtent(FVector(100.f, 200.f, 100.f));
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
	TriggerBox->SetGenerateOverlapEvents(true);

	TriggerBox->OnComponentBeginOverlap.AddDynamic(
		this, &ALevelTransitionVolume::OnTriggerOverlap);
}

void ALevelTransitionVolume::OnTriggerOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}

	if (bOnlyPlayerControlled)
	{
		const APawn* Pawn = Cast<APawn>(OtherActor);
		if (!Pawn || !Pawn->IsPlayerControlled())
		{
			return;
		}
	}

	if (!RequiredActorTag.IsNone() && !OtherActor->ActorHasTag(RequiredActorTag))
	{
		return;
	}

	PerformTransition(OtherActor);
}

void ALevelTransitionVolume::PerformTransition(AActor* InstigatorActor)
{
	UGameInstance* GI = GetGameInstance();
	ULevelTravelGameInstance* TravelGI = Cast<ULevelTravelGameInstance>(GI);
	if (!TravelGI || TravelGI->IsTransitionInProgress())
	{
		return;
	}

	switch (Target)
	{
	case ELevelTransitionTarget::Hub:
		TravelGI->ExitToHubLevel();
		break;
	case ELevelTransitionTarget::Game:
		TravelGI->EnterGameLevel();
		break;
	case ELevelTransitionTarget::Custom:
		TravelGI->TravelToLevel(CustomLevelName);
		break;
	default:
		break;
	}
}
