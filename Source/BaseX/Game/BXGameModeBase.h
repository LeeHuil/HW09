// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "BXGameModeBase.generated.h"

class ABXPlayerController;
/**
 * 
 */
UCLASS()
class BASEX_API ABXGameModeBase : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void OnPostLogin(AController* NewPlayer) override;

	FString GenerateSecretNumber();

	bool IsGuessNumberString(ABXPlayerController* InChattingPlayerController, const FString& InNumberString);

	FString JudgeResult(const FString& InSecretNumberString, const FString& InGuessNumberString);

	virtual void BeginPlay() override;

	void PrintChatMessageString(ABXPlayerController* InChattingPlayerController, const FString& InChatMessageString);

	void IncreaseGuessCount(ABXPlayerController* InChattingPlayerController);

	void ResetGame();

	void JudgeGame(ABXPlayerController* InChattingPlayerController, int InStrikeCount);

protected:
	FString SecretNumberString;

	TArray<TWeakObjectPtr<ABXPlayerController>>AllPlayerControllers;
};
