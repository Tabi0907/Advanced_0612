// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Templates/SubclassOf.h"
#include "PooledObjectData.generated.h"

USTRUCT(BlueprintType)
struct FPooledObjectData
{
	GENERATED_BODY()

	FPooledObjectData()
	{
		ActorTemplate = nullptr;
		PoolSize = 1;
		CanGrow = false;
		ActorName = TEXT("Default");
	}

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PoolData")
	TSubclassOf<AActor> ActorTemplate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PoolData")
	int32 PoolSize;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PoolData")
	bool CanGrow;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PoolData")
	FString ActorName;
};
