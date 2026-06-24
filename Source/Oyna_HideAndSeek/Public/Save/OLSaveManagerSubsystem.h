#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "OLSaveManagerSubsystem.generated.h"

UCLASS()
class OYNA_HIDEANDSEEK_API UOLSaveManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	static UOLSaveManagerSubsystem* Get(UObject* WorldContextObject);

	USaveGame* LoadSaveGame(const int32 SaveSlot = 1);
	void Save(USaveGame* SaveObject, const int32 SaveSlot = 1) const;
	USaveGame* CreateSaveGame(const TSubclassOf<USaveGame>& SaveClass, int32 SaveSlot) const;
	void DeleteSave(int32 SaveSlot) const;
	
	bool DoesSave(int32 SaveSlot) const;
	static FString GetCurrentUserSaveDir();
	FString GetSaveName(int32 SaveSlot) const;

};
