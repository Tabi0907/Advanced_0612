// Fill out your copyright notice in the Description page of Project Settings.


#include "PooledObject.h"
#include "ObjectPoolSubsystem.h"

void UPooledObject::Init(UObjectPoolSubsystem* OwnerSubsystem)
{
	bIsPoolActive = false;
	ObjectPoolSubsystem = OwnerSubsystem;
}

void UPooledObject::RecycleSelf()
{
	if (ObjectPoolSubsystem)
	{
		ObjectPoolSubsystem->RecyclePooledObject(this);
	}
}

void UPooledObject::OnComponentDestroyed(bool bDestroyingHierarchy)
{
	if (ObjectPoolSubsystem)
	{
		ObjectPoolSubsystem->OnPoolerCleanup.RemoveDynamic(this, &UPooledObject::RecycleSelf);
	}
	Super::OnComponentDestroyed(bDestroyingHierarchy);
}
