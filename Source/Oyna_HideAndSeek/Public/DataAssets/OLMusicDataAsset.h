#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "OLMusicDataAsset.generated.h"


UCLASS()
class OYNA_HIDEANDSEEK_API UOLMusicDataAsset : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> WinSound = nullptr;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> LoseSound = nullptr;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> HPLostSound = nullptr;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> WaitingSound = nullptr;
	
	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> CountdownSound = nullptr;
};
