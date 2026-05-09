// Fill out your copyright notice in the Description page of Project Settings.


#include "TurnManager.h"
#include "HunterCharacter.h"

// Sets default values
ATurnManager::ATurnManager()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void ATurnManager::BeginPlay()
{
	Super::BeginPlay();
	
}

void ATurnManager::SetActiveHunter(AHunterCharacter* Hunter)
{
	ActiveHunter = Hunter;
	ActiveHunter->RefreshForRound();
	OnMovementStateChanged.Broadcast(true);
}

void ATurnManager::HunterMovementDepleted()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Broadcasted"));
	OnMovementStateChanged.Broadcast(false);
}

