// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TurnManager.generated.h"

class AHunterCharacter;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMovementStateChanged, bool, state);

UCLASS()
class TACTICHUNTERS_API ATurnManager : public AActor
{
	GENERATED_BODY()

public:	
	// Sets default values for this actor's properties
	ATurnManager();

	UPROPERTY()
	AHunterCharacter* ActiveHunter;

	TArray<AHunterCharacter*> Hunters;
	int32 CurrentHunterIndex;

	UPROPERTY(BlueprintAssignable)
	FOnMovementStateChanged OnMovementStateChanged;

	void SetActiveHunter(AHunterCharacter* Hunter);

	UFUNCTION()
	void HunterMovementDepleted();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	

};
