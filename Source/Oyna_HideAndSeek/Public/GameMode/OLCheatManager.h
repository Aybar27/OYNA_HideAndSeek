#pragma once

#include "CoreMinimal.h"
#include "GameFramework/CheatManager.h"
#include "OLCheatManager.generated.h"

UCLASS()
class OYNA_HIDEANDSEEK_API UOLCheatManager : public UCheatManager
{
	GENERATED_BODY()
	
public:
	UFUNCTION(Exec)
	void ToggleDebugSending() const;
	
	UFUNCTION(Exec)
	void DebugReceivingByte(int32 Byte) const;
	
	UFUNCTION(Exec)
	void DebugReceivingBytes(const FString& Bytes) const;
	
	UFUNCTION(Exec)
	void SetGame005(const int32 Game005) const;
	
	UFUNCTION(Exec)
	void ToggleBitValueZero() const;

	// ==== HUD simulation cheats (Part 2A) — exercise HUD without hardware ====
	UFUNCTION(Exec)
	void SimulateLifeLost(int32 LaserID = 42);

	UFUNCTION(Exec)
	void SimulateScoreChange(int32 NewScore);

	UFUNCTION(Exec)
	void SimulateLevelComplete();

	UFUNCTION(Exec)
	void SimulateGameOver(const FString& Reason);

	UFUNCTION(Exec)
	void SimulateTimeRemaining(float Seconds);
	
	UFUNCTION(Exec)
	void SimulateSessionComplete();
};
