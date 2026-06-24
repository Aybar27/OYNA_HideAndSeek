#include "GameMode/OLGameMode.h"

#include "Kismet/GameplayStatics.h"
#include "Save/OLSaveManagerSubsystem.h"
#include "Systems/OLMain.h"

AOLGameMode::AOLGameMode()
{
}

void AOLGameMode::BeginPlay()
{
	Super::BeginPlay();
	
	if (UWorld* World = GetWorld())
	{
		World->OnWorldBeginPlay.AddUObject(this, &AOLGameMode::OnBeginPlay);
	}
}

bool AOLGameMode::SaveGame()
{
	UOLSaveManagerSubsystem* SaveManagerSubsystem = UOLSaveManagerSubsystem::Get(this);
	if (SaveObject && SaveManagerSubsystem)
	{
		SaveManagerSubsystem->Save(SaveObject, SaveSlot);
		
		UE_LOG(LogTemp, Warning, TEXT("Game is Saved"));
		return true;
	}
	
	UE_LOG(LogTemp, Error, TEXT("Game Failed to Save"));
	return false;
}

void AOLGameMode::OnBeginPlay()
{
	LoadGame();
}

void AOLGameMode::LoadGame()
{
	const UGameInstance* GameInstance = GetGameInstance();
	if (!GameInstance)
	{
		return;
	}
	
	UOLSaveManagerSubsystem* SaveManagerSubsystem = GameInstance->GetSubsystem<UOLSaveManagerSubsystem>();
	if (!SaveManagerSubsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("SaveManagerSubsystem is nullptr"));
	}

	if (SaveManagerSubsystem->DoesSave(SaveSlot))
	{
		SaveObject = SaveManagerSubsystem->LoadSaveGame(SaveSlot);
	}
	else
	{
		SaveObject = SaveManagerSubsystem->CreateSaveGame(SaveClass, SaveSlot);
	}
	
	if (IsValid(SaveObject))
	{
		UE_LOG(LogTemp, Warning, TEXT("Save is Loaded"));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Save is Failed to Load"));
	}
	
	if (AOLMain* OLMain = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass())))
	{
		OLMain->OnGameLoaded();
	}
}