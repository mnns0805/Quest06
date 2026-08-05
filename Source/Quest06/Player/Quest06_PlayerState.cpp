//Quest06_PlayerState.cpp

#include "Quest06_PlayerState.h"
#include "Net/UnrealNetwork.h"

AQuest06_PlayerState::AQuest06_PlayerState()
{
	bReplicates = true;
}

void AQuest06_PlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, Quest06_PlayerNameString);
	DOREPLIFETIME(ThisClass, CurrentGuessCount);
	DOREPLIFETIME(ThisClass, MaxGuessCount); // Q. MaxGuessCount가 프로퍼티 레플리케이션될 필요가 있을까?
}

FString AQuest06_PlayerState::GetPlayerInfoString()
{
	FString PlayerInfoString = Quest06_PlayerNameString + TEXT("(") + FString::FromInt(CurrentGuessCount) + TEXT("/") + FString::FromInt(MaxGuessCount) + TEXT(")");
	
	return PlayerInfoString;
}
