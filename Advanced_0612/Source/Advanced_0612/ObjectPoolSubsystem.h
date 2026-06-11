// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "PooledObjectData.h"
#include "ObjectPoolSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPoolerCleanupSignature);

USTRUCT(BlueprintType)
struct FSingleObjectPool
{
	GENERATED_BODY()

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Pool")
	TArray<TObjectPtr<class UPooledObject>> PooledObjects;
};

UCLASS()
class ADVANCED_0612_API UObjectPoolSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void InitializePools(const TArray<FPooledObjectData>& SetupData);

	UPROPERTY(BlueprintAssignable, Category = "Object Pool")
	FPoolerCleanupSignature OnPoolerCleanup;

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void Broadcast_PoolerCleanup();

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	AActor* GetPooledActor(FString Name);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecyclePooledObject(class UPooledObject* PoolCompRef);

	UFUNCTION(BlueprintCallable, Category = "Object Pool")
	void RecycleActor(AActor* PooledActor);

protected:
	UPROPERTY()
	TArray<FPooledObjectData> PooledObjectData;

	UPROPERTY()
	TArray<FSingleObjectPool> Pools;

private:
	void RegenItem(int32 PoolIndex, int32 PositionIndex);
};
