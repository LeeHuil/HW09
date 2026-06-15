// Fill out your copyright notice in the Description page of Project Settings.


#include "Controller/BXPlayerController.h"
#include "UI/BXChatInput.h"
#include "Kismet/KismetSystemLibrary.h"
#include "EngineUtils.h"
#include "BaseX.h"
#include "Kismet/GameplayStatics.h"
#include "Game/BXGameModeBase.h"
#include "Player/BXPlayerState.h"
#include "Net/UnrealNetwork.h"

ABXPlayerController::ABXPlayerController()
{
	bReplicates = true;
}

void ABXPlayerController::BeginPlay()
{
	Super::BeginPlay();
	if (IsLocalController() == false)
	{
		return;
	}

	FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (IsValid(ChatInputWidgetClass) == true)
	{
		ChatInputWidgetInstance = CreateWidget<UBXChatInput>(this, ChatInputWidgetClass);
		if (IsValid(ChatInputWidgetInstance) == true)
		{
			ChatInputWidgetInstance->AddToViewport();
		}
	}
	if (IsValid(NotificationTextWidgetClass) == true)
	{
		NotificationTextWidgetInstance = CreateWidget<UUserWidget>(this, NotificationTextWidgetClass);
		if (IsValid(NotificationTextWidgetInstance) == true)
		{
			NotificationTextWidgetInstance->AddToViewport();
		}
	}
}

void ABXPlayerController::SetChatMessageString(const FString& InChatMessageString)
{
	ChatMessageString = InChatMessageString;
	if (IsLocalController() == true)
	{
		ABXPlayerState* BXPS = GetPlayerState<ABXPlayerState>();
		if (IsValid(BXPS) == true)
		{
			FString CombinedMessageString = BXPS->PlayerNameString + TEXT(": ") + InChatMessageString;

			ServerRPCPrintChatMessageString(CombinedMessageString);
		}
	}
}

void ABXPlayerController::PrintChatMessageString(const FString& InChatMessageString)
{
	BaseXFunctionLibrary::MyPrintString(this, InChatMessageString, 10.f);
}

void ABXPlayerController::ClientRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	PrintChatMessageString(InChatMessageString);
}

void ABXPlayerController::ServerRPCPrintChatMessageString_Implementation(const FString& InChatMessageString)
{
	AGameModeBase* GM = UGameplayStatics::GetGameMode(this);
	if (IsValid(GM) == true)
	{
		ABXGameModeBase* BXGM = Cast<ABXGameModeBase>(GM);
		if (IsValid(BXGM) == true)
		{
			BXGM->PrintChatMessageString(this, InChatMessageString);
		}
	}
}

void ABXPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, NotificationText);
}