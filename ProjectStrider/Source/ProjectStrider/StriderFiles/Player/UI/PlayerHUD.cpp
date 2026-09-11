// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerHUD.h"

#include "Components/TextBlock.h"

void UPlayerHUD::ShowStats(int Score, int Wave)
{
	if (GameStats)
	{
		FString HUDText = "Score: ";
		HUDText.AppendInt(Score);
		HUDText.Append("\nWave: ");
		HUDText.AppendInt(Wave);
		
		GameStats->SetText(FText::FromString(HUDText));
	}
}

void UPlayerHUD::ChangeText(FText NewText)
{
	InteractText->SetText(NewText);
}
