#include "GameMode/OLCheatManager.h"

#include "CMD/OLCmdIO_YDGZObject.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/OLMain.h"
#include "GameMode/OLGameMode.h"
#include "Save/OLSaveObject.h"

void UOLCheatManager::ToggleDebugSending() const
{
	if (AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass())))
	{
		//Main->SetDebugSending(!Main->GetDebugSending());
	}
}

void UOLCheatManager::DebugReceivingByte(int32 Byte) const
{
	if (AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass())))
	{
		//Main->SetDebugReceiving(Byte);
	}
}

void UOLCheatManager::DebugReceivingBytes(const FString& Bytes) const
{
	if (AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass())))
	{
		TArray<FString> BytesIntArray;
		Bytes.ParseIntoArray(BytesIntArray, TEXT(","));
		
		for (const FString& Byte : BytesIntArray)
		{
			//Main->SetDebugReceiving(FCString::Atoi(*Byte));
		}
	}
}

void UOLCheatManager::SetGame005(const int32 Game005) const
{
	if (AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass())))
	{
		Main->SetGameMode(Game005);
	}
}

void UOLCheatManager::ToggleBitValueZero() const
{
	if (AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass())))
	{
		//Main->ToggleBitValueZeroYDGZ();
	}
}

// ==== HUD simulation cheats ====

void UOLCheatManager::SimulateLifeLost(int32 LaserID)
{
	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (!Main)
	{
		UE_LOG(LogTemp, Error, TEXT("[Cheat] SimulateLifeLost: AOLMain not found"));
		return;
	}

	const int32 NewLives = FMath::Max(0, Main->GetCurrentLives() - 1);
	Main->DebugBroadcastLaserHit(LaserID);
	Main->DebugBroadcastLivesChanged(NewLives);

	UE_LOG(LogTemp, Warning, TEXT("[Cheat] SimulateLifeLost: Laser=%d, Lives -> %d"),
		LaserID, NewLives);
}

void UOLCheatManager::SimulateScoreChange(int32 NewScore)
{
	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (!Main) return;
	Main->DebugBroadcastScoreChanged(NewScore);
	UE_LOG(LogTemp, Warning, TEXT("[Cheat] SimulateScoreChange: %d"), NewScore);
}

void UOLCheatManager::SimulateLevelComplete()
{
	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (!Main) return;

	FOLLevelResult R;
	R.Mode = Main->GetCurrentMode() != EOLGameMode::None
		? Main->GetCurrentMode() : EOLGameMode::Classic;
	R.Level = Main->GetCurrentLevel() > 0 ? Main->GetCurrentLevel() : 5;
	R.LivesLeft = Main->GetCurrentLives();
	R.LivesBonus = R.LivesLeft * 500;
	R.TimeUsed = 47.f;
	R.TimeBonus = 430;
	R.FinalScore = R.LivesBonus + R.TimeBonus;
	R.bVictory = true;
	R.Reason = TEXT("Уровень пройден");

	Main->DebugBroadcastLevelComplete(R);
	UE_LOG(LogTemp, Warning, TEXT("[Cheat] SimulateLevelComplete: %s Lvl %d, Score=%d"),
		*UEnum::GetValueAsString(R.Mode), R.Level, R.FinalScore);
}

void UOLCheatManager::SimulateGameOver(const FString& Reason)
{
	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (!Main) return;

	FOLLevelResult R;
	R.Mode = Main->GetCurrentMode() != EOLGameMode::None
		? Main->GetCurrentMode() : EOLGameMode::Classic;
	R.Level = Main->GetCurrentLevel() > 0 ? Main->GetCurrentLevel() : 5;
	R.LivesLeft = 0;
	R.FinalScore = 0;
	R.bVictory = false;
	R.Reason = Reason.IsEmpty() ? TEXT("Все жизни потеряны") : Reason;

	Main->DebugBroadcastGameOver(R);
	UE_LOG(LogTemp, Warning, TEXT("[Cheat] SimulateGameOver: %s, Reason=%s"),
		*UEnum::GetValueAsString(R.Mode), *R.Reason);
}

void UOLCheatManager::SimulateTimeRemaining(float Seconds)
{
	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (!Main) return;
	Main->DebugBroadcastTimeChanged(Seconds);
	UE_LOG(LogTemp, Warning, TEXT("[Cheat] SimulateTimeRemaining: %.1f sec"), Seconds);
}

void UOLCheatManager::SimulateSessionComplete()
{
	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (!Main) return;
	FOLSessionCompleteInfo R;
	//R.LevelsComplete = Main->GetSessionLevelsCompleted();
	R.OverallLevels = 10;
	Main->DebugBroadcastSessionComplete(R);
}

