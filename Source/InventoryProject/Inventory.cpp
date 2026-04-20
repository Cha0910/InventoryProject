// Fill out your copyright notice in the Description page of Project Settings.


#include "Inventory.h"
#include "Blueprint/UserWidget.h"

// Sets default values
AInventory::AInventory()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	
}

// Called when the game starts or when spawned
void AInventory::BeginPlay()
{
	Super::BeginPlay();

	InitializeData();
	
	if (InventoryWidgetClass)
	{
		UUserWidget* InventoryWidget = CreateWidget<UUserWidget>(GetWorld(), InventoryWidgetClass);
		if (InventoryWidget)
		{
			InventoryWidget->AddToViewport();

			APlayerController* PlayerController = GetWorld()->GetFirstPlayerController();
			if (PlayerController)
			{
				PlayerController->bShowMouseCursor = true;
				PlayerController->SetInputMode(FInputModeUIOnly());
				UE_LOG(LogTemp, Warning, TEXT("PlayerController found"));
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("PlayerController not found"));
			}
		}
	}
}

void AInventory::UseItem(int32 SlotIndex)
{
	if (!InventoryItems.IsValidIndex(SlotIndex))
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid slot index: %d"), SlotIndex);
		return;
	}

	FString ItemID = InventoryItems[SlotIndex];

	FItemData* FoundData = ItemDataTable.Find(ItemID);

	if (FoundData)
	{
		if (Titles.Contains(FoundData->RequiredTitle))
		{
			UE_LOG(LogTemp, Log, TEXT("Used item: %s"), *FoundData->ItemName);

			FString NewTitle = FString::Printf(TEXT("Used %s"), *ItemID);
			AddTitle(NewTitle);

			InventoryItems.RemoveAt(SlotIndex);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Title '%s' is required"), *FoundData->RequiredTitle);
		}
	}
}

void AInventory::AddTitle(FString NewTitle)
{
	Titles.Add(NewTitle);
	UE_LOG(LogTemp, Log, TEXT("Added title: %s"), *NewTitle);
}

void AInventory::InitializeData()
{
	FItemData Item01;
	Item01.ItemName = "Item01";
	Item01.Description = "Test Item 01";
	Item01.RequiredTitle = "None";
	FItemData Item02;
	Item02.ItemName = "Item02";
	Item02.Description = "Test Item 02";
	Item02.RequiredTitle = "Used Item01";
	FItemData Item03;
	Item03.ItemName = "Item03";
	Item03.Description = "Test Item 03";
	Item03.RequiredTitle = "Used Item02";

	ItemDataTable.Add("Item01", Item01);
	ItemDataTable.Add("Item02", Item02);
	ItemDataTable.Add("Item03", Item03);

	InventoryItems.Add("Item01");
	InventoryItems.Add("Item02");
	InventoryItems.Add("Item03");
	InventoryItems.Add("Item01");
	InventoryItems.Add("Item02");
	InventoryItems.Add("Item03");
	InventoryItems.Add("Item01");
	InventoryItems.Add("Item02");
	InventoryItems.Add("Item03");

	Titles.Add("None");
}

