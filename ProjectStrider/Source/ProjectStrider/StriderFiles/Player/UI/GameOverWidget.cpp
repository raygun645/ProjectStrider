// Fill out your copyright notice in the Description page of Project Settings.


#include "GameOverWidget.h"

#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"

void UGameOverWidget::NativeConstruct()
{
	if (PlayAgainButton)
	{
		PlayAgainButton->OnClicked.AddDynamic(this, &UGameOverWidget::PlayAgainButtonClicked);
	}
	if (QuitButton)
	{
		QuitButton->OnClicked.AddDynamic(this, &UGameOverWidget::QuitButtonClicked);
	}
	
	FInputModeUIOnly UIOnly;
	
	GetOwningPlayer()->SetInputMode(UIOnly);
	GetOwningPlayer()->bShowMouseCursor = true;
}

void UGameOverWidget::PlayAgainButtonClicked()
{
	UGameplayStatics::OpenLevel(this, "GraveyardLevel");
	FInputModeGameOnly GameOnly;
	GetOwningPlayer()->SetInputMode(GameOnly);
}

void UGameOverWidget::QuitButtonClicked()
{
	TEnumAsByte<EQuitPreference::Type> QuitPreference = EQuitPreference::Quit;
	
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(),QuitPreference, true);
}
