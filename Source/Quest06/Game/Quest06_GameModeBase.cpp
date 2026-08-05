// Quest06_GameModeBase.cpp

#include "Game/Quest06_GameModeBase.h"
#include "Quest06_GameStateBase.h"
#include "EngineUtils.h"
#include "SNegativeActionButton.h"
#include "Player/Quest06_PlayerController.h"
#include "Player/Quest06_PlayerState.h"


void AQuest06_GameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SecretNumberString = GenerateSecretNumber();
	
	UE_LOG(LogTemp, Error, TEXT("SecretNumberString: %s"), *SecretNumberString);
	
}

void AQuest06_GameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	auto* Quest06_PlayerController = Cast<AQuest06_PlayerController>(NewPlayer);
	if (IsValid(Quest06_PlayerController) == false) return;
	
	auto* Quest06_PlayerState = Quest06_PlayerController->GetPlayerState<AQuest06_PlayerState>();
	if (IsValid(Quest06_PlayerState) == false) return;
	
	auto* Quest06_GameStateBase =  GetGameState<AQuest06_GameStateBase>();
	if (IsValid(Quest06_GameStateBase) == false) return;
		
	Quest06_PlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));
	
	AllPlayerControllers.Add(Quest06_PlayerController);
	
	//레플리케이션 즉, 서버의 정보를 플레이어스테이트에 동기화 중이다.
	Quest06_PlayerState->SetQuest06_PlayerName(TEXT("Player") + FString::FromInt(AllPlayerControllers.Num()) + TEXT(": "));
	
	//플레이어 참여 소식을 모두에게 알림 (NetMulti)
	Quest06_GameStateBase->MulticastRPCBroadcastLoginMessage(Quest06_PlayerState->GetQuest06_PlayerName());
		
}

void AQuest06_GameModeBase::PrintChatMessageString(AQuest06_PlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	auto* Quest06_PlayerState = InChattingPlayerController->GetPlayerState<AQuest06_PlayerState>();
	if (IsValid(Quest06_PlayerState) == false) return;
	
	FString GuessNumberString = InChatMessageString.Right(3);
	
	//추측번호 채팅 시에는 카운트를 함
	if (IsGuessNumberString(GuessNumberString) == true)
	{
		IncreaseGuessCount(InChattingPlayerController);
		
		FString PlayerInfo = Quest06_PlayerState->GetPlayerInfoString();
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);
		
		FString CombinedMessageString = PlayerInfo + InChatMessageString + TEXT(" -> ") + JudgeResultString;
		
		//현재 존재하는 플레이어 검사 순회하면서 결과값 프린팅
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			auto* Quest06_PlayerController = Cast<AQuest06_PlayerController>(*It);
			if (IsValid(Quest06_PlayerController) == false) continue;
			//실제 호출은 당연히 컨트롤러에 있는 함수를 호출
			Quest06_PlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			
		}
		int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
		JudgeGame(InChattingPlayerController, StrikeCount);
	}
	
	//일반 채팅 시에는 카운트를 하지않음
	else
	{
		FString WrongAnswerString = FString::Printf(TEXT("Retry Answer"));
		
		FString PlayerInfo = Quest06_PlayerState->GetPlayerInfoString();
		FString CombinedMessageString = PlayerInfo + InChatMessageString;
		
		for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
		{
			auto* Quest06_PlayerController = Cast<AQuest06_PlayerController>(*It);
			if (IsValid(Quest06_PlayerController) == false) continue;
			
			Quest06_PlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			Quest06_PlayerController->ClientRPCPrintChatMessageString(WrongAnswerString);
		}
	}
	
}

void AQuest06_GameModeBase::IncreaseGuessCount(AQuest06_PlayerController* InChattingPlayerController)
{
	auto* Quest06_PlayerState = InChattingPlayerController->GetPlayerState<AQuest06_PlayerState>();
	if (IsValid(Quest06_PlayerState) == false) return;
	
	Quest06_PlayerState->IncreaseGuessCount();
}

void AQuest06_GameModeBase::ResetGame()
{	
	if (GetWorld()->GetTimerManager().IsTimerActive(ResetGameTimer))
 	{
 		GetWorld()->GetTimerManager().ClearTimer(ResetGameTimer);
 	}

	float DelayTime = 3.0f;
	GetWorld()->GetTimerManager().SetTimer(ResetGameTimer,this, &AQuest06_GameModeBase::OnResetGame,DelayTime,false);
}



void AQuest06_GameModeBase::OnResetGame()
{
	SecretNumberString = GenerateSecretNumber();
	UE_LOG(LogTemp, Error, TEXT("SecretNumberString: %s"), *SecretNumberString);
	
	for (AQuest06_PlayerController* Quest06_PlayerController : AllPlayerControllers)
	{
		if (IsValid(Quest06_PlayerController) == false) return;
		
		auto* Quest06_PlayerState = Quest06_PlayerController->GetPlayerState<AQuest06_PlayerState>();
		if (IsValid(Quest06_PlayerState) == false) return;
		
		Quest06_PlayerState->SetCurrentGuessCount(0);
		
		Quest06_PlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));
	}
}


void AQuest06_GameModeBase::JudgeGame(AQuest06_PlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (InStrikeCount == 3)
	{
		auto* Quest06_PlayerState = InChattingPlayerController->GetPlayerState<AQuest06_PlayerState>();
		for (AQuest06_PlayerController* Quest06_PlayerController : AllPlayerControllers)
		{
			if (IsValid(Quest06_PlayerState) == false) return;
			FString CombinedMessageString = Quest06_PlayerState->GetQuest06_PlayerName() + TEXT(" has won the game.");
			Quest06_PlayerController->NotificationText = FText::FromString(CombinedMessageString);
			Quest06_PlayerController->SetUIMode(false);
		}
		
		ResetGame();
	}
	
	else
	{
		bool bIsDraw = true;
		
		for (AQuest06_PlayerController* Quest06_PlayerController : AllPlayerControllers)
		{
			auto* Quest06_PlayerState = Quest06_PlayerController->GetPlayerState<AQuest06_PlayerState>();
			if (IsValid(Quest06_PlayerState) == false) return;
			
			if ((Quest06_PlayerState->GetCurrentGuessCount() < Quest06_PlayerState->GetMaxGuessCount()) == false) continue;
			
			bIsDraw = false;
			break;
		}

		if (bIsDraw == true)
		{
			for (AQuest06_PlayerController* Quest06_PlayerController : AllPlayerControllers)
			{
				Quest06_PlayerController->NotificationText = FText::FromString(TEXT("Draw..."));
			}
			
			ResetGame();
		}
	}
}

FString AQuest06_GameModeBase::GenerateSecretNumber()
{
	TArray<int32> Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}
	
	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandHelper(Numbers.Num());
		
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index); //특정 인덱스를 지우는 함수, 특정 값의 삭제는 .Remove(value)
	}

	return Result;
}

FString AQuest06_GameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if ((InSecretNumberString[i] == InGuessNumberString[i]) == true)
		{
			StrikeCount++;
		}
		
		if ((InSecretNumberString[i] == InGuessNumberString[i]) == false)
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar) == false) continue;
			
			BallCount++;				
		}
	}

	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("OUT");
	}

	return FString::Printf(TEXT("%dS %dB"), StrikeCount, BallCount);
}

bool AQuest06_GameModeBase::IsGuessNumberString(const FString& InNumberString)
{
	
	if ((InNumberString.Len() == 3) == false) return false;

	TSet<TCHAR> UniqueDigits;
	
	for (TCHAR C : InNumberString)
	{
		if (FChar::IsDigit(C) == false || C == '0') return false;
		
		UniqueDigits.Add(C);
	}

	if ((UniqueDigits.Num() == 3) == false) return false;
	
		
	return true;
}
