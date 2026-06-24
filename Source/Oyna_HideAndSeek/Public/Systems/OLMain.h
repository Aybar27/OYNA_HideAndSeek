#pragma once

#include "CoreMinimal.h"
#include "OLMusicComponent.h"
#include "CMD/OLUARTSerialPluginObject.h"
#include "CMD/OLCmdIO_YDGZObject.h"
#include "UI/OLMainWidget.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Actor.h"
#include "HUD/OLGameHUDWidget.h"
#include "OLMain.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLLivesChanged, int32, NewLives);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLScoreChanged, int32, NewScore);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLTimeChanged, float, RemainingSeconds);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnOLStateChanged, EOLGameMode, Mode, EOLGameState, State);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnOLLevelStarted, EOLGameMode, Mode, int32, Level);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLLevelCompleteEvent, const FOLLevelResult&, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLGameOverEvent, const FOLLevelResult&, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLLaserHit, int32, LaserID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLSessionCompleteEvent, const FOLSessionCompleteInfo&, Result);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnSetRecords, const int32, Today, const int32, Month, const int32, Overall);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnOLSessionTimeChanged, float, RemainingTime);

UCLASS()
class OYNA_HIDEANDSEEK_API AOLMain : public AActor
{
	GENERATED_BODY()

public:
	AOLMain();
	virtual void Tick(float DeltaTime) override;

	void SetGameMode(const int32 Game005) { GameMode = Game005; }
	int32 GetGameMode() const { return GameMode; }
	
	void CreateMainWidget();

	// ==== HUD EVENTS ====
	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLLivesChanged OnLivesChanged;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLScoreChanged OnScoreChanged;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLTimeChanged OnTimeChanged;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLStateChanged OnStateChanged;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLLevelStarted OnLevelStarted;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLLevelCompleteEvent OnLevelComplete;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLGameOverEvent OnGameOver;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLLaserHit OnLaserHit;

	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLSessionCompleteEvent OnSessionComplete;
	
	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnSetRecords OnSetRecords;
	
	UPROPERTY(BlueprintAssignable, Category = "OYNA|HUD")
	FOnOLSessionTimeChanged OnSessionTimeChanged;
	
	UFUNCTION(BlueprintCallable, Category = "OYNA|HUD")
	int32 GetCurrentLives() const { return CurrentLives; }

	UFUNCTION(BlueprintCallable, Category = "OYNA|HUD")
	int32 GetCurrentScore() const { return CurrentScore; }

	UFUNCTION(BlueprintCallable, Category = "OYNA|HUD")
	float GetRemainingSeconds() const { return RemainingSeconds; }

	UFUNCTION(BlueprintCallable, Category = "OYNA|HUD")
	EOLGameMode GetCurrentMode() const { return CurrentMode; }

	UFUNCTION(BlueprintCallable, Category = "OYNA|HUD")
	EOLGameState GetCurrentState() const { return CurrentState; }

	UFUNCTION(BlueprintCallable, Category = "OYNA|HUD")
	int32 GetCurrentLevel() const { return CurrentLevel; }

	// ==== NEW: Game HUD (Part 2A infra — widget class set from BP_OLMain) ====
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "OYNA|HUD")
	TSubclassOf<UUserWidget> GameHUDClass;

	UPROPERTY(BlueprintReadOnly, Category = "OYNA|HUD")
	TObjectPtr<UOLGameHUDWidget> GameHUDWidget = nullptr;

	// Debug broadcast hooks — used by cheat commands to exercise HUD without hardware.
	UFUNCTION(BlueprintCallable, Category = "OYNA|Debug")
	void DebugBroadcastLivesChanged(int32 NewLives) { OnLivesChanged.Broadcast(NewLives); }

	UFUNCTION(BlueprintCallable, Category = "OYNA|Debug")
	void DebugBroadcastScoreChanged(int32 NewScore) { OnScoreChanged.Broadcast(NewScore); }

	UFUNCTION(BlueprintCallable, Category = "OYNA|Debug")
	void DebugBroadcastTimeChanged(float Seconds) { OnTimeChanged.Broadcast(Seconds); }

	UFUNCTION(BlueprintCallable, Category = "OYNA|Debug")
	void DebugBroadcastLaserHit(int32 LaserID) { OnLaserHit.Broadcast(LaserID); }

	UFUNCTION(BlueprintCallable, Category = "OYNA|Debug")
	void DebugBroadcastLevelComplete(const FOLLevelResult& R) { OnLevelComplete.Broadcast(R); }

	UFUNCTION(BlueprintCallable, Category = "OYNA|Debug")
	void DebugBroadcastGameOver(const FOLLevelResult& R) { OnGameOver.Broadcast(R); }
	
	UFUNCTION(BlueprintCallable, Category = "OYNA|Debug")
	void DebugBroadcastSessionComplete(const FOLSessionCompleteInfo& R) { OnSessionComplete.Broadcast(R); }
	
	void OnGameLoaded();
	
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void Connect(int32 Port, int32 Baud);
	void Disconnect();
	
	UFUNCTION()
	void StartGame(EOLGameMode GameType, int32 Level);

	UFUNCTION()
	void OnSaveGame();
	
	UFUNCTION()
	void OnCountdown();
	
public:
	UFUNCTION(BlueprintPure)
	const TMap<EOLGameMode, int32>& GetUnlockedLevels() const { return UnlockedLevels; }

	void EndSession(const FString& Reason);
	UFUNCTION(BlueprintCallable)
	void SetUnlockedLevels(const EOLGameMode CurrentGameMode, int32 Level);
	
protected:
	UFUNCTION(BlueprintCallable)
	void SetGameOver();

	UFUNCTION()
	void ChangeConnectionType(bool UART);
	
	void SendLevelResultEvent(const TCHAR* EventName, const FOLLevelResult& Result);

	// Reset session state on session_start
	void ResetSessionState();

	// Called after each successful level — adds to cumulative score
	void AddCompletedLevel(const FOLLevelResult& Result);

	// Sends session_completed event to CRM
	void SendSessionCompletedEvent(const FString& Reason);

	// Handles session_end from CRM (operator_request, time_expired, all_completed)
	void HandleSessionEnd(const FString& Reason);
	void BeginSession(EOLGameMode Mode);

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<UOLMainWidget> MainWidgetClass = nullptr;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UOLMainWidget> MainWidget = nullptr;

	FString CurrentCrmSessionId;

	// === Cumulative session tracking (для накопительного счёта) ===
	// Добавлено для session lifecycle логики.
	// - SessionAccumulatedScore: сумма всех успешно пройденных
	//   уровней в текущей сессии (не сбрасывается при Game Over)
	// - SessionLevelsCompleted: счётчик пройденных уровней
	// - SessionStartTime: для расчёта длительности сессии в session_completed
	// - CurrentLevelAttemptNumber: для retry-логики (1, 2, 3... при перезапусках)
	UPROPERTY()
	int32 SessionAccumulatedScore = 0;

	UPROPERTY()
	int32 SessionLevelsCompleted = 0;

	UPROPERTY()
	double SessionStartTime = 0.0;
	
	UPROPERTY()
	float SessionPastTime = 0.0;

	UPROPERTY()
	int32 CurrentLevelAttemptNumber = 1;

	// Idempotency flag for session_completed (avoid double-send when both
	// "all_levels_completed" path and CRM session_cancel fire close together).
	UPROPERTY()
	bool bSessionCompletedSent = false;

	// ─── Bug #7: 10-minute session timer ──────────────────────────────────
	// One ticket = one session = 10 minutes on the stand. After expiry the
	// player finishes the current level (variant B) and then the session ends.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OYNA|Session")
	float SessionDurationSeconds = 600.0f;

	// True between session start (ResetSessionState / BridgeBeginSession) and
	// HandleSessionEnd. Drives the START button guard.
	UPROPERTY()
	bool bSessionActive = false;

	// True after 10-min timer expired but before current level finishes.
	// Blocks new levels and START presses; HandleSessionEnd fires from the
	// next OnLevelComplete / BridgeOnLevelComplete.
	UPROPERTY()
	bool bSessionFinalizing = false;

	FTimerHandle SessionTimerHandle;

	// Bound to SessionTimerHandle — sets bSessionFinalizing.
	void OnSessionTimerExpired();
	
	UPROPERTY()
	TObjectPtr<UOLCmdIO_YDGZObject> uartYDGZ = nullptr;
	
	UPROPERTY()
	TObjectPtr<UOLUARTSerialPluginObject> Serial = nullptr;
	
	bool bDebugSending = false;
	bool bDebugReceiving = false;
	
	bool bUART = true;
	int32 GameMode = 5;
	float LastLedChangeTime = 0.f;

protected:
	// Mirror of game state, kept in sync via Set* helpers.
	UPROPERTY() int32 CurrentLives = 3;
	UPROPERTY() int32 CurrentScore = 0;
	UPROPERTY() float RemainingSeconds = 0.f;
	UPROPERTY() EOLGameMode CurrentMode = EOLGameMode::None;
	UPROPERTY() EOLGameState CurrentState = EOLGameState::Idle;
	UPROPERTY() int32 CurrentLevel = 0;

	void SetLives(int32 NewLives);
	void SetScore(int32 NewScore);
	void SetRemainingSeconds(float Seconds);
	void SetGameState(EOLGameMode Mode, EOLGameState State);
	void SetGameLevel(int32 Level);
	
	TMap<EOLGameMode, int32> UnlockedLevels = 
		{
		{EOLGameMode::Classic, 1},
		{EOLGameMode::Dynamic, 1},
		{EOLGameMode::Chaos, 1},
		};

private:
	int32 ModeSwitchSentCount = 0;
	bool bFullInitDone = false;
	FTimerHandle HeartbeatTimer;

	// Periodic protocol heartbeat (1 Hz). Required for END button LED
	// to remain active. Mirrors Chinese SW behavior — sends
	// CMD0_SendCmd_Protocol every 1s.
	FTimerHandle ProtocolHeartbeatTimer;

	// Auto-restart timer fired 5s after Classic GAME OVER. Restarts the
	// same level in WaitingStart (ARMED) state. Cleared by any explicit
	// game start / session end so a manual override doesn't get clobbered.
	FTimerHandle GameOverRestartTimer;
	
protected:
	UPROPERTY(EditAnywhere, Category = "Components")
	TObjectPtr<UOLMusicComponent> MusicComponent = nullptr;
};
