// Quest06_PlayerController.cpp


#include "Player/Quest06_PlayerController.h"

#include "Quest06_PlayerState.h"
#include "EngineUtils.h"
#include "UI/Quest06_ChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Quest06/Quest06.h"
#include "Game/Quest06_GameModeBase.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"


AQuest06_PlayerController::AQuest06_PlayerController()
{
	bReplicates = true;
}

void AQuest06_PlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, NotificationText);
}


void AQuest06_PlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (IsLocalController() == false) return;

	if (IsValid(ChatInputWidgetClass) == false) return;
	
	ChatInputWidgetInstance = CreateWidget<UQuest06_ChatInput>(this, ChatInputWidgetClass);
	if (IsValid(ChatInputWidgetInstance) == true)
	{
		ChatInputWidgetInstance->AddToViewport();
	
		FInputModeUIOnly InputModeUIOnly;
		SetInputMode(InputModeUIOnly);
	}
	
	if (IsValid(NotificationTextWidgetClass) == false) return;
	
	NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
	if (IsValid(NotificationTextWidgetInstance) == true)
	{
		NotificationTextWidgetInstance->AddToViewport();
	}
	
}

void AQuest06_PlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;

	if (IsLocalController() == false) return;
	
	auto* Quest06_PlayerState = GetPlayerState<AQuest06_PlayerState>();
	if (IsValid(Quest06_PlayerState) == false) return;
	
	ServerRPCPrintChatMessageString(InChatMessageString);
	
}

void AQuest06_PlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	FString NetModeString = Quest06FunctionLibrary::GetNetModeString(this);
	FString  CombinedMessageString = FString::Printf(TEXT("[%s] %s"), *NetModeString, *InChatMessageString);
	Quest06FunctionLibrary::MyPrintString(this, CombinedMessageString, 10.f);
}

void AQuest06_PlayerController::SetUIMode(bool bIsStartGame)
{
	if (IsLocalController() == false) return;

	if (IsValid(ChatInputWidgetInstance) == false) return;

	if (bIsStartGame == true)
	{
		ChatInputWidgetInstance->SetVisibility(ESlateVisibility::Visible);

		FInputModeUIOnly InputModeUIOnly;
		InputModeUIOnly.SetWidgetToFocus(ChatInputWidgetInstance->TakeWidget());
        
		SetInputMode(InputModeUIOnly);
	}
	
	if (bIsStartGame == false)
	{
		ChatInputWidgetInstance->SetVisibility(ESlateVisibility::Collapsed);

		FInputModeGameOnly InputModeGameOnly;
		SetInputMode(InputModeGameOnly);
	}
}

void AQuest06_PlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	//서버가 클라이언트에게 메세지 전달
	PrintChatMessageString(InChatMessageString);
}

void AQuest06_PlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GameModeBase = UGameplayStatics::GetGameMode(this);
	if (IsValid(GameModeBase) == false) return;
	
	AQuest06_GameModeBase* Quest06_GameModeBase= Cast<AQuest06_GameModeBase>(GameModeBase);
	if (IsValid(Quest06_GameModeBase) == false) return;
	
	//클라이언트가 서버(게임모드베이스)로 메세지 전달
	Quest06_GameModeBase->PrintChatMessageString(this, InChatMessageString);
	
}
