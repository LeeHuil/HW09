// Fill out your copyright notice in the Description page of Project Settings.


#include "Game/BXGameModeBase.h"
#include "BXGameStateBase.h"
#include "Controller/BXPlayerController.h"
#include "EngineUtils.h"
#include "Player/BXPlayerState.h"
#include "Player/BXPlayerState.h"

void ABXGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	ABXPlayerController* BXPlayerController = Cast<ABXPlayerController>(NewPlayer);
	if (IsValid(BXPlayerController) == true)
	{
		BXPlayerController->NotificationText = FText::FromString(TEXT("Connected to the game server."));
		AllPlayerControllers.Add(BXPlayerController);

		static int32 PlayerNumber = 0;
		ABXPlayerState* BXPS = BXPlayerController->GetPlayerState<ABXPlayerState>();
		if (IsValid(BXPS) == true)
		{
			BXPS->PlayerNameString = TEXT("Player") + FString::FromInt(++PlayerNumber);
		}
		ABXGameStateBase* BXGameStateBase = GetGameState<ABXGameStateBase>();
		if (IsValid(BXGameStateBase) == true)
		{
			BXGameStateBase->MulticastRPCBroadcastLoginMessage(BXPS->PlayerNameString);
		}
	}
}

FString ABXGameModeBase::GenerateSecretNumber()
{
	TArray<int32>Numbers;
	for (int32 i = 1; i <= 9; ++i)
	{
		Numbers.Add(i);
	}

	FString Result;
	for (int32 i = 0; i < 3; ++i)
	{
		int32 Index = FMath::RandRange(0, Numbers.Num() - 1);
		Result.Append(FString::FromInt(Numbers[Index]));
		Numbers.RemoveAt(Index);
	}
	return Result;
}

bool ABXGameModeBase::IsGuessNumberString(ABXPlayerController* InChattingPlayerController, const FString& InNumberString)
{
	ABXPlayerState* BXPS = InChattingPlayerController->GetPlayerState<ABXPlayerState>();
	bool bCanPlay = false;
	do {
		if (InNumberString.Len() != 3)
		{
			break;
		}

		bool bIsUnique = true;
		TSet<TCHAR>UniqueDigits;
		for (TCHAR C : InNumberString)
		{
			if (FChar::IsDigit(C) == false || C == '0')
			{
				bIsUnique = false;
				break;
			}
			UniqueDigits.Add(C);
		}
		if (UniqueDigits.Num() <= 2)
		{

			for (int32 i = AllPlayerControllers.Num() - 1; i >= 0; --i)
			{
				ABXPlayerController* BXPlayerController = AllPlayerControllers[i].Get();
				if (IsValid(BXPlayerController) == true)
				{
					BXPlayerController->NotificationText = FText::FromString(TEXT("Please Input 3 Numbers"));
				}
			}
			bIsUnique = false;
		}
		if (bIsUnique == false)
		{
			break;
		}
		bCanPlay = true;
		if (BXPS->CurrentGuessCount >= BXPS->MaxGuessCount)
		{
			bCanPlay = false;
		}
	} while (false);
	return bCanPlay;
}

FString ABXGameModeBase::JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString)
{
	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		if (InSecretNumberString[i] == InGuessNumberString[i])
		{
			StrikeCount++;
		}
		else
		{
			FString PlayerGuessChar = FString::Printf(TEXT("%c"), InGuessNumberString[i]);
			if (InSecretNumberString.Contains(PlayerGuessChar))
			{
				BallCount++;
			}
		}
	}
	if (StrikeCount == 0 && BallCount == 0)
	{
		return TEXT("Out");
	}
	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void ABXGameModeBase::BeginPlay()
{
	Super::BeginPlay();

	SecretNumberString = GenerateSecretNumber();
}

void ABXGameModeBase::PrintChatMessageString(ABXPlayerController* InChattingPlayerController, const FString& InChatMessageString)
{
	int Index = InChatMessageString.Len() - 3;
	FString GuessNumberString = InChatMessageString.RightChop(Index);

	if (IsGuessNumberString(InChattingPlayerController,GuessNumberString) == true)
	{
		FString JudgeResultString = JudgeResult(SecretNumberString, GuessNumberString);

		IncreaseGuessCount(InChattingPlayerController);
		for (int32 i = AllPlayerControllers.Num() - 1; i >= 0; --i)
		{
			ABXPlayerController* BXPlayerController = AllPlayerControllers[i].Get();
			if (IsValid(BXPlayerController) == false)
			{
				AllPlayerControllers.RemoveAt(i);
				continue;
			}
			ABXPlayerState* BXPS = InChattingPlayerController->GetPlayerState<ABXPlayerState>();
			if (IsValid(BXPS) == true)
			{
					FString CombinedMessageString = InChatMessageString + TEXT(" -> ") + JudgeResultString + BXPS->GetPlayerInfoString();
					BXPlayerController->ClientRPCPrintChatMessageString(CombinedMessageString);
			}
		}

		int32 StrikeCount = FCString::Atoi(*JudgeResultString.Left(1));
		JudgeGame(InChattingPlayerController, StrikeCount);
	}
	else
	{
		for (int32 i = AllPlayerControllers.Num() - 1; i >= 0; --i)
		{
			ABXPlayerController* BXPlayerController = AllPlayerControllers[i].Get();
			if (IsValid(BXPlayerController) == false)
			{
				AllPlayerControllers.RemoveAt(i);
				continue;
			}
			BXPlayerController->ClientRPCPrintChatMessageString(InChatMessageString);
		}
	}
}

void ABXGameModeBase::IncreaseGuessCount(ABXPlayerController* InChattingPlayerController)
{
	ABXPlayerState* BXPS = InChattingPlayerController->GetPlayerState<ABXPlayerState>();
	if (IsValid(BXPS) == true)
	{
		BXPS->CurrentGuessCount++;
	}
}

void ABXGameModeBase::ResetGame()
{
	SecretNumberString = GenerateSecretNumber();

	for (int32 i = AllPlayerControllers.Num() - 1; i >= 0; --i)
	{
		ABXPlayerController* BXPlayerController = AllPlayerControllers[i].Get();
		if (IsValid(BXPlayerController) == true)
		{
			ABXPlayerState* BXPS = BXPlayerController->GetPlayerState<ABXPlayerState>();
			if (IsValid(BXPS) == true)
			{
				BXPS->CurrentGuessCount = 0;
			}
		}
	}
}

void ABXGameModeBase::JudgeGame(ABXPlayerController* InChattingPlayerController, int InStrikeCount)
{
	if (3 == InStrikeCount)
	{
		ABXPlayerState* BXPS = InChattingPlayerController->GetPlayerState<ABXPlayerState>();

		for (int32 i = AllPlayerControllers.Num() - 1; i >= 0; --i)
		{
			ABXPlayerController* BXPlayerController = AllPlayerControllers[i].Get();
			if (IsValid(BXPlayerController) == true)
			{
				if (IsValid(BXPS) == true)
				{
					FString CombinedMessageString = BXPS->PlayerNameString + TEXT(" has won the game.");
					BXPlayerController->NotificationText = FText::FromString(CombinedMessageString);
				}
			}
		}
		ResetGame();
	}
	else
	{
		bool bIsDraw = true;
		for (int32 i = AllPlayerControllers.Num() - 1; i >= 0; --i)
		{
			ABXPlayerController* BXPlayerController = AllPlayerControllers[i].Get();
			if (IsValid(BXPlayerController) == true)
			{
				ABXPlayerState* BXPS = BXPlayerController->GetPlayerState<ABXPlayerState>();
				if (IsValid(BXPS) == true)
				{
					if (BXPS->CurrentGuessCount < BXPS->MaxGuessCount)
					{
						bIsDraw = false;
						break;
					}
				}
			}
		}

		if (true == bIsDraw)
		{
			for (int32 i = AllPlayerControllers.Num() - 1; i >= 0; --i)
			{
				ABXPlayerController* BXPlayerController = AllPlayerControllers[i].Get();
				if (IsValid(BXPlayerController) == true)
				{
					BXPlayerController->NotificationText = FText::FromString(TEXT("Draw."));
				}
			}
			ResetGame();
		}
	}
}