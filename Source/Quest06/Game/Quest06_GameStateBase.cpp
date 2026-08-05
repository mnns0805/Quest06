// Quest06_GameStateBase.cpp


#include "Quest06_GameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Player/Quest06_PlayerController.h"

void AQuest06_GameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	//서버가 아니어야만 함수 실행 가능
	if (HasAuthority() == true) return;
	
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (IsValid(PlayerController) == false) return;
		
	auto* Quest06_PlayerController = Cast<AQuest06_PlayerController>(PlayerController);
	if (IsValid(Quest06_PlayerController) == false) return;
	
	
	FString NotificationString = InNameString + TEXT(" has joined the game.");
	//모든 컨트롤러에게 플레이어 참여 소식을 알림
	Quest06_PlayerController->PrintChatMessageString(NotificationString);	
}
