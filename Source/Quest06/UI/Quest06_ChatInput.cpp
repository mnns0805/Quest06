// Quest06_ChatInput.cpp


#include "UI/Quest06_ChatInput.h"

#include "Components/EditableTextBox.h"
#include "Player/Quest06_PlayerController.h"

void UQuest06_ChatInput::NativeConstruct()
{
	Super::NativeConstruct();

	if (EditableTextBox_ChatInput->
		OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->
		OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UQuest06_ChatInput::NativeDestruct()
{
	Super::NativeDestruct();

	if (EditableTextBox_ChatInput->
		OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		EditableTextBox_ChatInput->
		OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UQuest06_ChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == false) return;
		
		auto* OwningQuest06_PlayerController = Cast<AQuest06_PlayerController>(OwningPlayerController);
		if (IsValid(OwningQuest06_PlayerController) == false) return;
		
		OwningQuest06_PlayerController->SetChatMessageString(Text.ToString());
		EditableTextBox_ChatInput->SetText(FText());
	}
	
}