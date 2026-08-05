//Quest06_PlayerState.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Quest06_PlayerState.generated.h"

UCLASS()
class QUEST06_API AQuest06_PlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	AQuest06_PlayerState();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	FString GetPlayerInfoString();
	
	FString GetQuest06_PlayerName() { return Quest06_PlayerNameString; };
	void SetQuest06_PlayerName(FString NewPlayerName) { Quest06_PlayerNameString = NewPlayerName; };
	
		
	int32 GetCurrentGuessCount() { return CurrentGuessCount; };
	void SetCurrentGuessCount(int32 NewGuessCount) { CurrentGuessCount = NewGuessCount; };
	void IncreaseGuessCount() { ++CurrentGuessCount; };
	
	int32 GetMaxGuessCount() { return MaxGuessCount; };
	
	
protected:
	UPROPERTY(Replicated)
	FString Quest06_PlayerNameString = "None";
	
	UPROPERTY(Replicated)
	int32 CurrentGuessCount = 0;

	UPROPERTY(Replicated)
	int32 MaxGuessCount = 3;
	

	
};
