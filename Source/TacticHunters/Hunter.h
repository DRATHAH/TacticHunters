// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "Hunter.generated.h"

UCLASS(BlueprintType)
class TACTICHUNTERS_API UHunter : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	UHunter();

	// Variables
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Health = 50;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int32 Movement = 1000;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FString HunterName;
};
