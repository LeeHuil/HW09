// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/BXChatInput.h"
#include "Components/EditableTextBox.h"
#include "Controller/BXPlayerController.h"

void UBXChatInput::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == false)
	{
		EditableTextBox_ChatInput->OnTextCommitted.AddDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UBXChatInput::NativeDestruct()
{
	Super::NativeDestruct();

	if (EditableTextBox_ChatInput->OnTextCommitted.IsAlreadyBound(this, &ThisClass::OnChatInputTextCommitted) == true)
	{
		EditableTextBox_ChatInput->OnTextCommitted.RemoveDynamic(this, &ThisClass::OnChatInputTextCommitted);
	}
}

void UBXChatInput::OnChatInputTextCommitted(const FText& Text, ETextCommit::Type CommitMethod)
{
	if (CommitMethod == ETextCommit::OnEnter)
	{
		APlayerController* OwningPlayerController = GetOwningPlayer();
		if (IsValid(OwningPlayerController) == true)
		{
			ABXPlayerController* OwningBXPlayerController = Cast<ABXPlayerController>(OwningPlayerController);
			if(IsValid(OwningBXPlayerController) == true)
			{
				OwningBXPlayerController->SetChatMessageString(Text.ToString());
			
				EditableTextBox_ChatInput->SetText(FText());
			}
		}
	}
}