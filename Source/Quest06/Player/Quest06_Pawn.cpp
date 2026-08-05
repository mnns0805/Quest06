// Quest06_Pawn.cpp


#include "Quest06_Pawn.h"
#include "Quest06.h"


void AQuest06_Pawn::BeginPlay()
{
	Super::BeginPlay();

	FString NetRoleString = Quest06FunctionLibrary::GetRoleString(this);
	
	FString CombinedString = FString::Printf(TEXT("Quest06_Pawn::BeginPlay() %s [%s]"),
		*Quest06FunctionLibrary::GetNetModeString(this), *NetRoleString);
	
	Quest06FunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}

void AQuest06_Pawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	FString NetRoleString = Quest06FunctionLibrary::GetRoleString(this);
	
	FString CombinedString = FString::Printf(TEXT("Quest06_Pawn::PossessedBy() %s [%s]"), 
		*Quest06FunctionLibrary::GetNetModeString(this), *NetRoleString);
	
	Quest06FunctionLibrary::MyPrintString(this, CombinedString, 10.f);
}
