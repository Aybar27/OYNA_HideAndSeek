#pragma once

#include "CoreMinimal.h"
#include "Types/Types.h"
#include "Structs.generated.h"

USTRUCT(BlueprintType)
struct OYNA_HIDEANDSEEK_API FOLLedInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	int32 ID = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 Row = 0;

	UPROPERTY(BlueprintReadOnly)
	int32 Col = 0;

	UPROPERTY(BlueprintReadOnly)
	EOLLEDState Status = EOLLEDState::Off;

	UPROPERTY(BlueprintReadOnly)
	EOLColorTypes Color = EOLColorTypes::Off;
};

USTRUCT(BlueprintType)
struct OYNA_HIDEANDSEEK_API FOLPlayerInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	int32 ID = 0;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	FName Name = TEXT("");

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	int32 Points = 0;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	int32 MaxPoints = 0;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	float Time = 0.0f;

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	int32 Lives = 0;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	int32 UnlockedLevel = 3;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	EOLGameMode UnlockedGameMode = EOLGameMode::Classic;
};

USTRUCT(BlueprintType)
struct OYNA_HIDEANDSEEK_API FOLSessionCompleteInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	int32 LevelsComplete = 0;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	int32 OverallLevels = 0;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FOLPlayerInfo> PlayerInfos = {};
};