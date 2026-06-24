#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/GameMode.h"
#include "Save/OLSaveManagerSubsystem.h"
#include "OLGameMode.generated.h"

UCLASS()
class OYNA_HIDEANDSEEK_API AOLGameMode : public AGameMode
{
    GENERATED_BODY()
public:
    AOLGameMode();
    virtual void BeginPlay() override;
    
    UFUNCTION(BlueprintCallable)
    bool SaveGame();
    
    UFUNCTION(BlueprintPure)
    USaveGame* GetSaveObject() const { return SaveObject; }
    
protected:
    void OnBeginPlay();
    void LoadGame();
    
    UPROPERTY()
    TObjectPtr<USaveGame> SaveObject = nullptr;
    
    UPROPERTY(EditAnywhere)
    TSubclassOf<USaveGame> SaveClass = nullptr;
    
    UPROPERTY(EditAnywhere)
    int32 SaveSlot = 1;
};