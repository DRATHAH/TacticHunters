// Fill out your copyright notice in the Description page of Project Settings.


#include "HunterCharacter.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "Kismet/GameplayStatics.h"
#include "TurnManager.h"
#include "Hunter.h"

// Sets default values
AHunterCharacter::AHunterCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AHunterCharacter::BeginPlay()
{
	Super::BeginPlay();
	AController* Control = GetController();

	if (!Control)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, TEXT("No controller"));
	}
	else
	{
		FString Message = FString::Printf(TEXT("Controller: %s"), *GetNameSafe(Control));
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, Message);
	}

	CurrentHealth = BaseHealth;
	CurrentMovementPoints = BaseMovementPoints;

	FString DistanceMsg = FString::Printf(TEXT("Movement at start: %d"), BaseMovementPoints);
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Orange, DistanceMsg);
}

// Called every frame
void AHunterCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void AHunterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AHunterCharacter::RefreshForRound()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::White, TEXT("Refreshed"));
	CurrentMovementPoints = BaseMovementPoints;
}

void AHunterCharacter::MoveToLocation_Implementation(FVector TargetLocation)
{
	AAIController* AIController = Cast<AAIController>(GetController());
	int32 PointCost = (int)(FVector::Distance(TargetLocation, GetActorLocation()) + 0.5f);
	if (AIController && PointCost <= CurrentMovementPoints)
	{
		CurrentMovementPoints -= PointCost;
		AIController->MoveToLocation(TargetLocation);
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Leftover Movement Points: %d"), CurrentMovementPoints));
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, FString::Printf(TEXT("Movement Points: %d"), CurrentMovementPoints));
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::Printf(TEXT("Movement Points: %d"), PointCost));
	}

	if (CurrentMovementPoints <= 100)
	{
		OnMovementDepleted();
	}
}

void AHunterCharacter::SnapToTile_Implementation(FVector TileLocation)
{
	FVector Snapped = TileLocation;
	Snapped.Z = TileLocation.Z + 90.f;
	SetActorLocation(Snapped);
}

void AHunterCharacter::OnMovementDepleted()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Ran out"));
	TurnManager = Cast<ATurnManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ATurnManager::StaticClass()));
	if (TurnManager)
	{
		TurnManager->HunterMovementDepleted();
	}
}

void AHunterCharacter::InitializeStats()
{
	if (HunterData)
	{
		BaseHealth = HunterData->Health;
		BaseMovementPoints = HunterData->Movement;
	}
}

