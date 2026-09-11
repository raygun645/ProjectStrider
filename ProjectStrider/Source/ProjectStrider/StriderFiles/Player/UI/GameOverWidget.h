// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameOverWidget.generated.h"

/**
 * 
 */
UCLASS()
class PROJECTSTRIDER_API UGameOverWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UButton* PlayAgainButton;
	
	UPROPERTY(EditAnywhere, meta = (BindWidget))
	class UButton* QuitButton;
	
	virtual void NativeConstruct() override;
	
	UFUNCTION()
	void PlayAgainButtonClicked();
	
	UFUNCTION()
	void QuitButtonClicked();
	
};
