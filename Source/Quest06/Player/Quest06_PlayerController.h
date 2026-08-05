// Quest06_PlayerController.h

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "Quest06_PlayerController.generated.h"

class UQuest06_ChatInput;


UCLASS()
class QUEST06_API AQuest06_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AQuest06_PlayerController();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;

	UPROPERTY(Replicated, BlueprintReadOnly)
	FText NotificationText;
	
	UFUNCTION(Client, Reliable)
	void ClientRPCPrintChatMessageString(const FString& InChatMessageString);

	UFUNCTION(Server, Reliable)
	void ServerRPCPrintChatMessageString(const FString& InChatMessageString);
	
	
	void SetChatMessageString(const FString& InChatMessageString);
	void PrintChatMessageString(const FString& InChatMessageString);
	
	void SetUIMode(bool bIsStartGame);
	
protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UQuest06_ChatInput> ChatInputWidgetClass;

	UPROPERTY()
	TObjectPtr<UQuest06_ChatInput> ChatInputWidgetInstance;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UUserWidget> NotificationTextWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UUserWidget> NotificationTextWidgetInstance;

	FString ChatMessageString;
	
};
