// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Inventory.generated.h"

class UUserWidget;

USTRUCT(BlueprintType)
struct FItemData
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	FString ItemName; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	FString Description; 

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	FString RequiredTitle; 
};

UCLASS()
class INVENTORYPROJECT_API AInventory : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AInventory();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TArray<FString> InventoryItems;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TMap<FString, FItemData> ItemDataTable;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	TSet<FString> Titles;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> InventoryWidgetClass;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void UseItem(int32 SlotIndex);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddTitle(FString NewTitle);

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	void InitializeData();
public:	

};
