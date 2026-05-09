// Fill out your copyright notice in the Description page of Project Settings.


#include "GridTile.h"
#include "Kismet/GameplayStatics.h"
#include "TurnManager.h"

// Sets default values
AGridTile::AGridTile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	TileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TileMesh"));
	RootComponent = TileMesh;

	// Enable mouse interaction
	TileMesh->SetGenerateOverlapEvents(true);
	TileMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TileMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// Bind hover events
	TileMesh->OnBeginCursorOver.AddDynamic(this, &AGridTile::OnHoverStart);
	TileMesh->OnEndCursorOver.AddDynamic(this, &AGridTile::OnHoverEnd);
	TileMesh->OnClicked.AddDynamic(this, &AGridTile::OnTileClick);
}

// Called when the game starts or when spawned
void AGridTile::BeginPlay()
{
	Super::BeginPlay();
	TileMesh->SetMaterial(0, DefaultMaterial);

	// Get the Turn Manager
	ATurnManager* TM = Cast<ATurnManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ATurnManager::StaticClass()));
	if (TM)
	{
		TM->OnMovementStateChanged.AddDynamic(this, &AGridTile::UpdateGlow);
	}
}

void AGridTile::OnHoverStart(UPrimitiveComponent* TouchedComponent)
{
	if (canGlow)
	{
		TileMesh->SetMaterial(0, HoverMaterial);
	}
}

void AGridTile::OnHoverEnd(UPrimitiveComponent* TouchedComponent)
{
	TileMesh->SetMaterial(0, DefaultMaterial);
}

void AGridTile::OnTileClick_Implementation(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	if (canGlow)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Blue, TEXT("Clicked grid"));
	}
}

void AGridTile::UpdateGlow(bool state)
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Updated"));
	canGlow = state;
}

