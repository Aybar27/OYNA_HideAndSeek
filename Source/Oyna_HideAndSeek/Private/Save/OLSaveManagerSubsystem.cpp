#include "Save/OLSaveManagerSubsystem.h"

#include "Kismet/GameplayStatics.h"

UOLSaveManagerSubsystem* UOLSaveManagerSubsystem::Get(UObject* WorldContextObject)
{
	if (!IsValid(WorldContextObject))
	{
		return nullptr;
	}
	if (UGameInstance* GameInstance = UGameplayStatics::GetGameInstance(WorldContextObject))
	{
		return GameInstance->GetSubsystem<UOLSaveManagerSubsystem>();
	}
	return nullptr;
}

USaveGame* UOLSaveManagerSubsystem::LoadSaveGame(const int32 SaveSlot)
{
	const FString FileName = GetSaveName(SaveSlot);
	const FString SaveDir = GetCurrentUserSaveDir();
	const FString FullPath = FPaths::Combine(SaveDir, FileName);

	TArray<uint8> SaveData = {};
	if (FFileHelper::LoadFileToArray(SaveData, *FullPath))
	{
		return UGameplayStatics::LoadGameFromMemory(SaveData);
	}
	return nullptr;
}

void UOLSaveManagerSubsystem::Save(USaveGame* SaveObject, const int32 SaveSlot) const
{
	if (IsValid(SaveObject))
	{
		const FString FileName = GetSaveName(SaveSlot);
		FString CurrentUserSaveDir = GetCurrentUserSaveDir();
		const FString FullPath = FPaths::Combine(CurrentUserSaveDir, FileName);
        
		TArray<uint8> SaveData = {};
		if (UGameplayStatics::SaveGameToMemory(SaveObject, SaveData))
		{
			FFileHelper::SaveArrayToFile(SaveData, *FullPath);
		}
	}
}

USaveGame* UOLSaveManagerSubsystem::CreateSaveGame(const TSubclassOf<USaveGame>& SaveClass, const int32 SaveSlot) const
{
	if (DoesSave(SaveSlot))
	{
		DeleteSave(SaveSlot);
	}

	USaveGame* SaveGameObject = Cast<USaveGame>(UGameplayStatics::CreateSaveGameObject(SaveClass));
	if (SaveGameObject)
	{
		Save(SaveGameObject, SaveSlot);
	}
	return SaveGameObject;
}

void UOLSaveManagerSubsystem::DeleteSave(const int32 SaveSlot) const
{
	const FString& FileName = GetSaveName(SaveSlot);
	const FString& CurrentUserSaveDir = GetCurrentUserSaveDir();
	const FString& FullPath = FPaths::Combine(CurrentUserSaveDir, FileName);
	IFileManager::Get().Delete(*FullPath);
}

bool UOLSaveManagerSubsystem::DoesSave(const int32 SaveSlot) const
{
	const FString& FileName = GetSaveName(SaveSlot);
	const FString& CurrentUserSaveDir = GetCurrentUserSaveDir();
	const FString& FullPath = FPaths::Combine(CurrentUserSaveDir, FileName);
	return IFileManager::Get().FileExists(*FullPath);
}

FString UOLSaveManagerSubsystem::GetCurrentUserSaveDir()
{
	const FString& UserIdStr = TEXT("User");
	const FString& BaseDir = FPaths::ProjectSavedDir() / TEXT("SaveGames");
	const FString& SaveDir = BaseDir / UserIdStr;
	IFileManager::Get().MakeDirectory(*SaveDir, true);
	return SaveDir;
}

FString UOLSaveManagerSubsystem::GetSaveName(const int32 SaveSlot) const
{
	return FString::Printf(TEXT("Save%i"), SaveSlot);
}
