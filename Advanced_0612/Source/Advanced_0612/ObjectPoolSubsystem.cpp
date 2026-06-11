// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjectPoolSubsystem.h"
#include "PooledObject.h"
#include "Engine/World.h"

void UObjectPoolSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
}

void UObjectPoolSubsystem::Deinitialize()
{
	OnPoolerCleanup.Clear();
	Super::Deinitialize();
}

void UObjectPoolSubsystem::InitializePools(const TArray<FPooledObjectData>& SetupData)
{
	UWorld* World = GetWorld();
	if (!World) return;

	PooledObjectData = SetupData;
	Pools.Empty();

	FActorSpawnParameters SpawnParams;
	for (int32 PoolIndex = 0; PoolIndex < PooledObjectData.Num(); PoolIndex++)
	{
		FSingleObjectPool CurrentPoolIndex;
		SpawnParams.Name = FName(FString::Printf(TEXT("Pool_%s_%d"), *PooledObjectData[PoolIndex].ActorName, PoolIndex));
		SpawnParams.NameMode = FActorSpawnParameters::ESpawnActorNameMode::Requested;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		for (int32 ObjectIndex = 0; ObjectIndex < PooledObjectData[PoolIndex].PoolSize; ObjectIndex++)
		{
			AActor* SpawnedActor = World->SpawnActor<AActor>(PooledObjectData[PoolIndex].ActorTemplate, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
			if (!SpawnedActor) continue;

			SpawnedActor->SetActorLabel(SpawnedActor->GetName());

			UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
			PoolComp->RegisterComponent();
			SpawnedActor->AddInstanceComponent(PoolComp);
			PoolComp->Init(this);

			CurrentPoolIndex.PooledObjects.Add(PoolComp);

			SpawnedActor->SetActorHiddenInGame(true);
			SpawnedActor->SetActorEnableCollision(false);
			SpawnedActor->SetActorTickEnabled(false);
		}
		Pools.Add(CurrentPoolIndex);
	}
}

void UObjectPoolSubsystem::Broadcast_PoolerCleanup()
{
	OnPoolerCleanup.Broadcast();
}

AActor* UObjectPoolSubsystem::GetPooledActor(FString Name)
{
	int32 PoolCount = Pools.Num();
	int32 CurrentPoolIndex = -1;

	for (int32 i = 0; i < PoolCount; i++)
	{
		if (PooledObjectData[i].ActorName == Name)
		{
			CurrentPoolIndex = i;
			break;
		}
	}

	if (CurrentPoolIndex == -1) { return nullptr; }

	int32 PooledObjectCount = Pools[CurrentPoolIndex].PooledObjects.Num();
	int32 FirstAvailable = -1;

	for (int32 i = 0; i < PooledObjectCount; i++)
	{
		if (Pools[CurrentPoolIndex].PooledObjects[i] != nullptr)
		{
			if (!Pools[CurrentPoolIndex].PooledObjects[i]->bIsPoolActive)
			{
				FirstAvailable = i;
				break;
			}
		}
		else
		{
			RegenItem(CurrentPoolIndex, i);
			FirstAvailable = i;
			break;
		}
	}

	if (FirstAvailable >= 0)
	{
		UPooledObject* ToReturn = Pools[CurrentPoolIndex].PooledObjects[FirstAvailable];
		ToReturn->bIsPoolActive = true;

		OnPoolerCleanup.AddUniqueDynamic(ToReturn, &UPooledObject::RecycleSelf);

		AActor* ToReturnActor = ToReturn->GetOwner();
		ToReturnActor->SetActorHiddenInGame(false);
		ToReturnActor->SetActorEnableCollision(true);
		ToReturnActor->SetActorTickEnabled(true);

		return ToReturnActor;
	}

	if (!PooledObjectData[CurrentPoolIndex].CanGrow) { return nullptr; }

	UWorld* World = GetWorld();
	if (!World) return nullptr;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = World->SpawnActor<AActor>(PooledObjectData[CurrentPoolIndex].ActorTemplate, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	if (!SpawnedActor) return nullptr;

	SpawnedActor->SetActorLabel(SpawnedActor->GetName());

	UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
	PoolComp->RegisterComponent();
	SpawnedActor->AddInstanceComponent(PoolComp);
	PoolComp->Init(this);

	Pools[CurrentPoolIndex].PooledObjects.Add(PoolComp);
	PoolComp->bIsPoolActive = true;

	OnPoolerCleanup.AddUniqueDynamic(PoolComp, &UPooledObject::RecycleSelf);

	SpawnedActor->SetActorHiddenInGame(false);
	SpawnedActor->SetActorEnableCollision(true);
	SpawnedActor->SetActorTickEnabled(true);

	return SpawnedActor;
}

void UObjectPoolSubsystem::RecyclePooledObject(UPooledObject* PoolCompRef)
{
	if (!PoolCompRef) return;

	OnPoolerCleanup.RemoveDynamic(PoolCompRef, &UPooledObject::RecycleSelf);

	PoolCompRef->bIsPoolActive = false;
	AActor* ReturningActor = PoolCompRef->GetOwner();
	if (ReturningActor)
	{
		ReturningActor->SetActorHiddenInGame(true);
		ReturningActor->SetActorEnableCollision(false);
		ReturningActor->SetActorTickEnabled(false);
		ReturningActor->SetActorLocation(FVector::ZeroVector);
	}
}

void UObjectPoolSubsystem::RecycleActor(AActor* PooledActor)
{
	if (!PooledActor) return;

	if (UPooledObject* PoolCompRef = Cast<UPooledObject>(PooledActor->GetComponentByClass(UPooledObject::StaticClass())))
	{
		RecyclePooledObject(PoolCompRef);
	}
}

void UObjectPoolSubsystem::RegenItem(int32 PoolIndex, int32 PositionIndex)
{
	UWorld* World = GetWorld();
	if (!World) return;

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AActor* SpawnedActor = World->SpawnActor<AActor>(PooledObjectData[PoolIndex].ActorTemplate, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	if (!SpawnedActor) return;

	SpawnedActor->SetActorLabel(SpawnedActor->GetName());

	UPooledObject* PoolComp = NewObject<UPooledObject>(SpawnedActor);
	PoolComp->RegisterComponent();
	SpawnedActor->AddInstanceComponent(PoolComp);
	PoolComp->Init(this);

	Pools[PoolIndex].PooledObjects[PositionIndex] = PoolComp;

	SpawnedActor->SetActorHiddenInGame(true);
	SpawnedActor->SetActorEnableCollision(false);
	SpawnedActor->SetActorTickEnabled(false);
}