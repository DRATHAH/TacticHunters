// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "HunterCharacter.generated.h"

class ATurnManager;
class UHunter;

UCLASS()
class TACTICHUNTERS_API AHunterCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AHunterCharacter();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 BaseHealth;
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 CurrentHealth;

	UPROPERTY(BlueprintReadWrite)
	int32 BaseMovementPoints;
	UPROPERTY()
	int32 CurrentMovementPoints;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Data")
	UHunter* HunterData;

	UPROPERTY(EditAnywhere)
	ATurnManager* TurnManager;

	// Resets modified variables like how much they can move and actions they can take
	UFUNCTION()
	void RefreshForRound();

	// Move Hunter to location when clicking on a grid (clicking in GridTile and THPlayerController
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void MoveToLocation(FVector TargetLocation);
	// Snaps Hunter to middle of the grid
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void SnapToTile(FVector TileLocation);
	// Notifies other scripts when the active Hunter runs out of movement
	UFUNCTION()
	void OnMovementDepleted();

	// Initializes stats from the Hunter data asset
	UFUNCTION()
	void InitializeStats();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
