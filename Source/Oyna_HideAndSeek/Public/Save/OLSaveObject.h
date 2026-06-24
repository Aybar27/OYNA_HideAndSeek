#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Types/Types.h"
#include "OLSaveObject.generated.h"


UCLASS()
class OYNA_HIDEANDSEEK_API UOLSaveObject : public USaveGame
{
	GENERATED_BODY()
	
public:
	// Hardware grid geometry. Settings UI writes via Blueprint; AOLMain mirrors
	// into UOLCmdIO_YDGZObject (SetColumn/SetRow) at BeginPlay and on serial
	// re-init. Total lasers = Columns × Rows (used by parser bounds & RAW Init).
	UPROPERTY(SaveGame, BlueprintReadWrite)
	int32 Columns = 8;

	// Default 6 matches the stand rig (8×6 = 48 lasers). Forum rig uses 12×8 = 96.
	UPROPERTY(SaveGame, BlueprintReadWrite)
	int32 Rows = 6;
	
	UPROPERTY(SaveGame, BlueprintReadWrite)
	TArray<int32> Channels = {48, 0, 48, 0, 1, 1};
	
	UPROPERTY(SaveGame, BlueprintReadWrite)
	int32 LaserSensitivity = 100;
	
	UPROPERTY(SaveGame, BlueprintReadWrite)
	int32 ButtonDelay = 10;
	
	UPROPERTY(SaveGame, BlueprintReadWrite)
	int32 LevelTime = 90;
	
	UPROPERTY(SaveGame, BlueprintReadWrite)
	int32 LifeAmount = 3;
	
	UPROPERTY(SaveGame, BlueprintReadWrite)
	EOLLayoutType LayoutType = EOLLayoutType::UpLeftBottom;

	// Per-venue sensor polarity.
	// false (default, Riviera): bit=1 = beam intact, bit=0 = blocked.
	// true  (Forum):            bit=1 = beam blocked, bit=0 = intact.
	// Mirrored into UOLCmdIO_YDGZObject by AOLMain at BeginPlay / on save.
	UPROPERTY(SaveGame, BlueprintReadWrite)
	bool bInvertSensorPolarity = false;

	UPROPERTY(SaveGame, BlueprintReadWrite)
	bool TurnOnMusic = true;
	
	UPROPERTY(SaveGame, BlueprintReadWrite)
	TArray<int32> Password = {1, 2, 3, 4};
};
