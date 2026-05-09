// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridTile.generated.h"

class ATurnManager;

UCLASS()
class TACTICHUNTERS_API AGridTile : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGridTile();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* TileMesh; // Actual mesh of the grid tile
	UPROPERTY(EditAnywhere)
	UMaterialInterface* DefaultMaterial;
	UPROPERTY(EditAnywhere)
	UMaterialInterface* HoverMaterial;

	bool canGlow = true;

	// Hover events
	UFUNCTION()
	void OnHoverStart(UPrimitiveComponent* TouchedComponent);

	UFUNCTION()
	void OnHoverEnd(UPrimitiveComponent* TouchedComponent);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OnTileClick(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

	UFUNCTION()
	void UpdateGlow(bool state);
};
