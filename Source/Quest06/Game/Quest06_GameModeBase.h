// Quest06_GameModeBase.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Quest06_GameModeBase.generated.h"

/**
 *
 */
UCLASS()
class QUEST06_API AQuest06_GameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void BeginPlay() override;
	virtual void OnPostLogin(AController* NewPlayer) override;	
	
	FString GenerateSecretNumber();
	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);
	
	void PrintChatMessageString(class AQuest06_PlayerController* InChattingPlayerController, const FString& InChatMessageString);
	
	bool IsGuessNumberString(const FString& InNumberString);
	void IncreaseGuessCount(class AQuest06_PlayerController* InChattingPlayerController);
	
	void ResetGame();
	void JudgeGame(AQuest06_PlayerController* InChattingPlayerController, int InStrikeCount);
	void OnResetGame();
	
	
protected:
	FString SecretNumberString;
	
	FTimerHandle ResetGameTimer;
	
	TArray<TObjectPtr<AQuest06_PlayerController>> AllPlayerControllers;
	

};
