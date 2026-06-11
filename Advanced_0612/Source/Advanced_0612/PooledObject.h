// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PooledObject.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class ADVANCED_0612_API UPooledObject : public UActorComponent
{
	GENERATED_BODY()

public:
	void Init(class UObjectPoolSubsystem* OwnerSubsystem);

	UFUNCTION(BlueprintCallable, Category = "Pool Object")
	void RecycleSelf();

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Pool Object")
	bool bIsPoolActive;

private:
	UPROPERTY()
	TObjectPtr<class UObjectPoolSubsystem> ObjectPoolSubsystem;

	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;
};