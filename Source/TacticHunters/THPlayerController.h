// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "THPlayerController.generated.h"

class AGridTile;
class AHunterCharacter;
class ATurnManager;
class UHunter;

UCLASS()
class TACTICHUNTERS_API ATHPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATHPlayerController();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	virtual void SetupInputComponent() override;

public:
	UFUNCTION()
	void OnLeftClick();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	UInputAction* ClickAction;

	UPROPERTY(EditAnywhere)
	ATurnManager* TurnManager;

	// Selecting Hunters for battle
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<UHunter*> SelectedHunters;
	UFUNCTION()
	void AddHunter(UHunter* NewHunter);
};
