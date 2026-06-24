#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "DataAssets/OLMusicDataAsset.h"
#include "Types/Types.h"
#include "OLMusicComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class OYNA_HIDEANDSEEK_API UOLMusicComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UOLMusicComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	void PlaySound(USoundBase* Sound) const;

	UFUNCTION()
	void OnLaserHit(int32 LaserID);

	UFUNCTION()
	void OnStateChanged(EOLGameMode Mode, EOLGameState State);
	
	UFUNCTION()
	void OnLevelComplete(const FOLLevelResult& Result);
	
	UFUNCTION()
	void OnGameOver(const FOLLevelResult& Result);
	
	EOLGameState GetGameState() const;
	
	UPROPERTY()
	TObjectPtr<UAudioComponent> AudioComponent = nullptr;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<UOLMusicDataAsset> MusicDataAsset = nullptr;
};
