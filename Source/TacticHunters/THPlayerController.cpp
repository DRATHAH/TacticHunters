// Fill out your copyright notice in the Description page of Project Settings.


#include "THPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputMappingContext.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "GridTile.h"
#include "HunterCharacter.h"
#include "TurnManager.h"
#include "Hunter.h"

ATHPlayerController::ATHPlayerController()
{
	bShowMouseCursor = true;
	bEnableMouseOverEvents = true;
	bEnableClickEvents = true;
}

// Called when the game starts or when spawned
void ATHPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}

	FInputModeGameAndUI InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	TurnManager = Cast<ATurnManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ATurnManager::StaticClass()));
	if (TurnManager)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, TEXT("Turn Manager found"));
	}
	else
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, TEXT("Turn Manager not found"));
	}

	// Find first Hunter in level (temporary)
	for (TActorIterator<AHunterCharacter> It(GetWorld()); It; ++It)
	{
		if (TurnManager)
		{
			GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, TEXT("Set hunter"));
			TurnManager->SetActiveHunter(*It);
			break;
		}
	}
}

void ATHPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInput->BindAction(ClickAction, ETriggerEvent::Started, this, &ATHPlayerController::OnLeftClick);
	}
}

void ATHPlayerController::OnLeftClick()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Cyan, TEXT("Left Clicked"));

	FHitResult Hit;
	GetHitResultUnderCursor(ECC_Visibility, false, Hit);

	if (!Hit.GetActor()) return;

	AGridTile* Tile = Cast<AGridTile>(Hit.GetActor());
	if (!Tile) return;

	if (TurnManager && TurnManager->ActiveHunter)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Magenta, TEXT("Sent Hunter"));
		FVector TargetLocation = Tile->GetActorLocation();
		TurnManager->ActiveHunter->MoveToLocation(TargetLocation);
	}
}

void ATHPlayerController::AddHunter(UHunter* NewHunter)
{
	if (SelectedHunters.Num() < 2)
	{
		SelectedHunters.Emplace(NewHunter);
	}
	else
	{
		SelectedHunters.RemoveAt(0);
		SelectedHunters.Emplace(NewHunter);
	}
	for (UHunter* hunter : SelectedHunters)
	{
		FString Message = FString::Printf(TEXT("Hunter: %s"), *hunter->HunterName);
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, Message);
	}
}
