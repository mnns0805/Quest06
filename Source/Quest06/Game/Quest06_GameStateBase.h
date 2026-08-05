// Quest06_GameStateBase.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "Quest06_GameStateBase.generated.h"

/**
 *
 */
UCLASS()
class QUEST06_API AQuest06_GameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	UFUNCTION(NetMulticast, Reliable)
	void MulticastRPCBroadcastLoginMessage(
		const FString& InNameString = FString(TEXT("XXXXXXX")));//TODO 나중에 디폴트 고칠거임

};
