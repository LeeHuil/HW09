// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/BXGameStateBase.h"

#include "Kismet/GameplayStatics.h"
#include "Controller/BXPlayerController.h"

void ABXGameStateBase::MulticastRPCBroadcastLoginMessage_Implementation(const FString& InNameString)
{
	if (GetNetMode() != NM_DedicatedServer)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		if (IsValid(PC) == true)
		{
			ABXPlayerController* BXPC = Cast<ABXPlayerController>(PC);
			if (IsValid(BXPC) == true)
			{
				FString NotificationString = InNameString + TEXT(" has Joined the game");
				BXPC->PrintChatMessageString(NotificationString);
			}
		}
	}
}