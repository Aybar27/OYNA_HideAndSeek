#include "OYNA_HideAndSeek/Public/Systems/OLMain.h"

#include "UI/OLMainWidget.h"
#include "Blueprint/UserWidget.h"
#include "CMD/OLUARTSerialPluginObject.h"
#include "GameMode/OLGameMode.h"
#include "HUD/OLGameHUDWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Save/OLSaveObject.h"

static bool bInitSent = false;

static FString CrmModeToString(EOLGameMode Mode)
{
	switch (Mode)
	{
	case EOLGameMode::Classic:
		return TEXT("classic");
	case EOLGameMode::Dynamic:
		return TEXT("dynamic");
	case EOLGameMode::Chaos:
		return TEXT("chaos");
	default:
		return TEXT("none");
	}
}

AOLMain::AOLMain()
{
	PrimaryActorTick.bCanEverTick = true;
	
	MusicComponent = CreateDefaultSubobject<UOLMusicComponent>(TEXT("MusicComponent"));
}

void AOLMain::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (bSessionActive)
	{
		SessionPastTime += DeltaTime;
		OnSessionTimeChanged.Broadcast(SessionDurationSeconds - SessionPastTime);
		
		if (SessionPastTime >= SessionDurationSeconds)
		{
			EndSession(TEXT("Time is over"));
		}
	}
}

void AOLMain::OnGameLoaded()
{
	OnSaveGame();
}

void AOLMain::BeginPlay()
{
	Super::BeginPlay();

	UE_LOG(LogTemp, Warning, TEXT("~~[AOLMain::BeginPlay]~~"));
	
	if (!GetWorld())
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::BeginPlay] World is NUll"));
		return;
	}
	
	CreateMainWidget();
	
	Serial = NewObject<UOLUARTSerialPluginObject>(this);
	uartYDGZ = NewObject<UOLCmdIO_YDGZObject>(this);

	if (!uartYDGZ)
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::BeginPlay] UOLCmdIO_YDGZObject is Null"));
		return;
	}
	if (!Serial)
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::BeginPlay] UOLUARTSerialPluginObject is Null"));
		return;
	}
	
	UE_LOG(LogTemp, Warning, TEXT("[AOLMain::BeginPlay] UOLCmdIO_YDGZObject is Created"));
	UE_LOG(LogTemp, Warning, TEXT("[AOLMain::BeginPlay] UOLUARTSerialPluginObject is Created"));

	// -------- connect transport -> protocol --------
	Serial->OnUartByte.BindUObject(uartYDGZ, &UOLCmdIO_YDGZObject::ProcessIncomingByte);

	// -------- connect protocol -> transport --------
	uartYDGZ->OnSendPacket.AddUObject(Serial, &UOLUARTSerialPluginObject::SendData);

	/*
	// -------- protocol -> gameplay --------
	uartYDGZ->OnLaserTriggered.AddUObject(this, &AOLMain::HandleButton);
	uartYDGZ->OnCoinInserted.AddUObject(this, &AOLMain::HandleCoin);
	uartYDGZ->OnButtonPressed.AddUObject(this, &AOLMain::HandlePhysicalButton);*/

	uartYDGZ->InitWorldObject(this);
	Serial->Init(3, 115200);

	if (const AOLGameMode* OLGameMode = Cast<AOLGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		if (const UOLSaveObject* SaveObject = Cast<UOLSaveObject>(OLGameMode->GetSaveObject()))
		{
			/*
			uartYDGZ->SetRow(SaveObject->Rows);
			uartYDGZ->SetColumn(SaveObject->Columns);
			uartYDGZ->SetLaserOrigin(SaveObject->LayoutType);
			uartYDGZ->SetSensorPolarity(SaveObject->bInvertSensorPolarity);*/
		}
	}

	// Delay first Init by 3 seconds — controller needs time after USB power-up
	FTimerHandle InitDelayHandle;
	GetWorldTimerManager().SetTimer(InitDelayHandle, [this]()
	{
		if (uartYDGZ)
		{
			uartYDGZ->CMD0_SendCmd_ModeSwitch();
			uartYDGZ->CMD0_SendCmd_Line();
			uartYDGZ->CMD0_SendCmd_Protocol();
			//SetAllLEDs(EOLColorTypes::Off);
			UE_LOG(LogTemp, Warning, TEXT("[AOLMain] Delayed Init sent (3s after port open)"));

			// Protocol heartbeat — periodic re-send of CMD0_SendCmd_Protocol
			// (86 00 01 01 01 02 02 02 02 11) every 1 second.
			// Required for END button LED to stay active (Chinese SW behavior).
			GetWorldTimerManager().SetTimer(ProtocolHeartbeatTimer,
				[this]() { if (uartYDGZ) uartYDGZ->CMD0_SendCmd_Protocol(); },
				1.0f, true, 1.0f);
			UE_LOG(LogTemp, Warning, TEXT("[AOLMain] Protocol heartbeat started (1Hz, for END LED)"));
		}
	}, 3.0f, false);
	
	//SetLEDInfo();
}

void AOLMain::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	bInitSent = false;
	GetWorldTimerManager().ClearTimer(HeartbeatTimer);
	GetWorldTimerManager().ClearTimer(ProtocolHeartbeatTimer);
	GetWorldTimerManager().ClearTimer(GameOverRestartTimer);
	Disconnect();

	if (Serial)
	{
		Serial->Close();
		Serial->MarkAsGarbage();
	}
	if (uartYDGZ)
	{
		uartYDGZ->MarkAsGarbage();
	}
	if (MainWidget)
	{
		MainWidget->RemoveFromParent();
	}
	if (GameHUDWidget)
	{
		GameHUDWidget->RemoveFromParent();
	}
	
	Super::EndPlay(EndPlayReason);
}

void AOLMain::CreateMainWidget()
{
	/*if (MainWidgetClass)
	{
		MainWidget = CreateWidget<UOLMainWidget>(UGameplayStatics::GetPlayerController(GetWorld(), 0), MainWidgetClass);
		if(MainWidget)
		{
			MainWidget->AddToViewport();
			MainWidget->OnConfirmConfigs.AddDynamic(this, &AOLMain::SetOneLED);
			MainWidget->OnConfirmAllLeds.AddDynamic(this, &AOLMain::SetAllLEDs);
			MainWidget->OnConfirmPortChange.AddDynamic(this, &AOLMain::Connect);
			MainWidget->OnSelectGameType.AddDynamic(this, &AOLMain::TurnOnGame);
			MainWidget->OnStopGames.AddDynamic(this, &AOLMain::StopGames);
			MainWidget->OnChangeConnectionType.AddDynamic(this, &AOLMain::ChangeConnectionType);

			UE_LOG(LogTemp, Warning, TEXT("[AOLMain::BeginPlay] MainWidget is Created"));
		}
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::BeginPlay] MainWidgetClass is Null"));
	}

	if (!MainWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::BeginPlay] MainWidget is Null"));
	}*/

	// === GameHUDWidget (new game HUD layer, optional — nullptr-safe) ===
	if (GameHUDClass)
	{
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
		{
			GameHUDWidget = CreateWidget<UOLGameHUDWidget>(PC, GameHUDClass);
			if (GameHUDWidget)
			{
				GameHUDWidget->AddToViewport(10); // Z-order 10: above MainWidget operator panel
				GameHUDWidget->OnGameStart.AddDynamic(this, &AOLMain::StartGame);
				GameHUDWidget->OnGameSaved.AddDynamic(this, &AOLMain::OnSaveGame);
				GameHUDWidget->OnCountdown.AddDynamic(this, &AOLMain::OnCountdown);

				UE_LOG(LogTemp, Warning, TEXT("[AOLMain] GameHUDWidget created and added to viewport"));
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("[AOLMain] Failed to create GameHUDWidget"));
			}
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[AOLMain] GameHUDClass not set - HUD will not be shown"));
	}
	
	if (!GameHUDWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::BeginPlay] GameHUDWidget is Null"));
	}
}

void AOLMain::Connect(const int32 Port, int32 Baud)
{
	if (bInitSent)
	{
		UE_LOG(LogTemp, Warning, TEXT("[AOLMain::Connect] Already initialized — skipping"));
		return;
	}

	//Serial->Init(3, 115200);
	if (!IsValid(Serial))
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::Connect] UART Serial Plugin is Null"));
		return;
	}
	if (!IsValid(uartYDGZ))
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::Connect] uartYDGZ is Null"));
		return;
	}

	if ((Port != Serial->GetPortNo()) || (Baud != Serial->GetBaudRate()))
	{
		Serial->Init(Port, Baud);
		uartYDGZ->CMD0_SendCmd_ModeSwitch();
		FPlatformProcess::Sleep(0.05f);
		uartYDGZ->CMD0_SendCmd_Line();
		FPlatformProcess::Sleep(0.05f);
		uartYDGZ->CMD0_SendCmd_Protocol();
		FPlatformProcess::Sleep(0.05f);
		// Ensure 20 Hz heartbeat is running after user-initiated Connect.
		// Activate START channel immediately — controller requires continuous
		// alternating poll (canon 3.6); deferring caused stand-test handshake
		// failure 15:23. See InitDelay comment above. (Reverts Hotfix Part 2 / 2.1.)
		if (!HeartbeatTimer.IsValid() || !GetWorldTimerManager().IsTimerActive(HeartbeatTimer))
		{
			
		}
		if (!ProtocolHeartbeatTimer.IsValid() || !GetWorldTimerManager().IsTimerActive(ProtocolHeartbeatTimer))
		{
			GetWorldTimerManager().SetTimer(ProtocolHeartbeatTimer,
				[this]() { if (uartYDGZ) uartYDGZ->CMD0_SendCmd_Protocol(); },
				1.0f, true, 1.0f);
			UE_LOG(LogTemp, Warning, TEXT("[AOLMain::Connect] Protocol heartbeat restarted"));
		}
		bInitSent = true;
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("[AOLMain::OnPortChange] Port change is the same as current port connection"));
	}
}

void AOLMain::Disconnect()
{
	if (!Serial)
	{
		UE_LOG(LogTemp, Error, TEXT("[AOLMain::Disconnect] UART Serial Plugin is Null"));
		return;
	}
	
	Serial->Close();
}

void AOLMain::StartGame(const EOLGameMode GameType, const int32 Level)
{
}

void AOLMain::OnSaveGame()
{
	if (const AOLGameMode* OLGameMode = Cast<AOLGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		if (const UOLSaveObject* SaveObject = Cast<UOLSaveObject>(OLGameMode->GetSaveObject()))
		{
			if (uartYDGZ)
			{
				/*
				uartYDGZ->SetRow(SaveObject->Rows);
				uartYDGZ->SetColumn(SaveObject->Columns);
				uartYDGZ->SetLaserOrigin(SaveObject->LayoutType);
				uartYDGZ->SetSensorPolarity(SaveObject->bInvertSensorPolarity);*/
			}

			SetLives(SaveObject->LifeAmount);
		}
	}
}

void AOLMain::OnCountdown()
{
	SetGameState(CurrentMode, EOLGameState::Countdown);
}

void AOLMain::SetGameOver()
{
	UE_LOG(LogTemp, Warning, TEXT("~~[AOLMain::SetGameOver]~~"));
	if (MainWidget)
	{
		MainWidget->ShowGameOver();
	}
	if (Serial)
	{
		Serial->Close();
	}
}

void AOLMain::ChangeConnectionType(bool UART)
{
	bUART = UART;
}

void AOLMain::SendLevelResultEvent(const TCHAR* EventName, const FOLLevelResult& Result)
{
	if (CurrentCrmSessionId.IsEmpty())
	{
		return;
	}

	TSharedPtr<FJsonObject> Json = MakeShared<FJsonObject>();
	Json->SetStringField(TEXT("event"), EventName);
	Json->SetStringField(TEXT("session_id"), CurrentCrmSessionId);
	Json->SetNumberField(TEXT("level"), Result.Level);
	Json->SetNumberField(TEXT("attempt_number"), 1);
	Json->SetNumberField(TEXT("duration_seconds"), FMath::Max(1, FMath::RoundToInt(Result.TimeUsed)));
	Json->SetNumberField(TEXT("final_score"), Result.FinalScore);
	Json->SetNumberField(TEXT("lives_left"), Result.LivesLeft);
	Json->SetNumberField(TEXT("lives_bonus"), Result.LivesBonus);
	Json->SetNumberField(TEXT("time_bonus"), Result.TimeBonus);
	Json->SetNumberField(TEXT("time_used"), Result.TimeUsed);
	Json->SetBoolField(TEXT("victory"), Result.bVictory);
	Json->SetStringField(TEXT("reason"), Result.Reason);
	Json->SetStringField(TEXT("mode"), CrmModeToString(Result.Mode));

	FString OutString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutString);
	FJsonSerializer::Serialize(Json.ToSharedRef(), Writer);
	//DriverWSClient->SendMessage(OutString);
}

// === Cumulative session tracking implementation ===
// Added 2026-04-25 to support session lifecycle:
// - cumulative score across multiple levels
// - retry/attempt tracking
// - session_completed event when session ends

void AOLMain::ResetSessionState()
{
	SessionAccumulatedScore = 0;
	SessionLevelsCompleted = 0;
	SessionStartTime = FPlatformTime::Seconds();
	CurrentLevelAttemptNumber = 1;
	bSessionCompletedSent = false;
	bSessionActive = true;
	bSessionFinalizing = false;

	// Bug #7: start 10-minute session timer.
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(SessionTimerHandle);
		World->GetTimerManager().SetTimer(
			SessionTimerHandle, this, &AOLMain::OnSessionTimerExpired,
			SessionDurationSeconds, false);
	}

	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Session] State reset (score=0, levels=0, attempt=1, timer=%.0fs)"),
		SessionDurationSeconds);
}

void AOLMain::OnSessionTimerExpired()
{
	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Session] 10-min timer expired. Finalizing — current level "
			 "will finish, then session ends. (Variant B: graceful)"));
	bSessionFinalizing = true;
}

void AOLMain::AddCompletedLevel(const FOLLevelResult& Result)
{
	if (!Result.bVictory)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("[AOLMain::Session] Level %d NOT victory, score not added (current accumulated=%d)"),
			Result.Level, SessionAccumulatedScore);
		return;
	}

	SessionAccumulatedScore += Result.FinalScore;
	SessionLevelsCompleted += 1;
	CurrentLevelAttemptNumber = 1;  // reset attempt counter for next level

	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Session] Level %d completed: +%d → accumulated=%d (levels=%d)"),
		Result.Level, Result.FinalScore, SessionAccumulatedScore, SessionLevelsCompleted);
}

void AOLMain::SendSessionCompletedEvent(const FString& Reason)
{
	if (CurrentCrmSessionId.IsEmpty())
	{
		UE_LOG(LogTemp, Warning,
			TEXT("[AOLMain::Session] SendSessionCompletedEvent skipped (no client or sessionId)"));
		return;
	}

	const double DurationSec = FPlatformTime::Seconds() - SessionStartTime;

	TSharedPtr<FJsonObject> Json = MakeShared<FJsonObject>();
	Json->SetStringField("event", "session_completed");
	Json->SetStringField("session_id", CurrentCrmSessionId);
	Json->SetNumberField("total_score", SessionAccumulatedScore);
	Json->SetNumberField("levels_completed", SessionLevelsCompleted);
	Json->SetNumberField("session_duration_seconds", FMath::Max(1, FMath::RoundToInt(DurationSec)));
	Json->SetStringField("reason", Reason);

	FString OutString;
	TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&OutString);
	FJsonSerializer::Serialize(Json.ToSharedRef(), Writer);
	//DriverWSClient->SendMessage(OutString);

	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Session] session_completed sent: total_score=%d, levels=%d, duration=%.1fs, reason=%s"),
		SessionAccumulatedScore, SessionLevelsCompleted, DurationSec, *Reason);
	
	FOLSessionCompleteInfo R;
	R.LevelsComplete = SessionLevelsCompleted;
	R.OverallLevels = 10;
	OnSessionComplete.Broadcast(R);
}

void AOLMain::HandleSessionEnd(const FString& Reason)
{
	if (bSessionCompletedSent)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("[AOLMain::Session] HandleSessionEnd skipped (already sent), reason=%s"),
			*Reason);
		return;
	}
	bSessionCompletedSent = true;

	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Session] HandleSessionEnd called, reason=%s"),
		*Reason);

	// Cancel any pending Classic auto-restart — session is ending.
	GetWorldTimerManager().ClearTimer(GameOverRestartTimer);

	// Stop all game modes (any of them might be active)
	//if (ClassicMode) ClassicMode->StopGame();
	// TODO: Dynamic/Chaos StopGame — добавить когда будем подключать их

	// Send accumulated score to CRM
	SendSessionCompletedEvent(Reason);

	// Clear session state for next session
	SessionAccumulatedScore = 0;
	SessionLevelsCompleted = 0;
	SessionStartTime = 0.0;
	SessionPastTime = 0.0;
	CurrentLevelAttemptNumber = 1;
	CurrentCrmSessionId.Empty();

	// Bug #7: clear timer and session flags
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(SessionTimerHandle);
	}
	bSessionActive = false;
	bSessionFinalizing = false;

	// Reset HUD to idle state. Use None so the Bug #8 START guard triggers
	// (previously hardcoded to Classic which left CurrentMode set).
	SetGameState(EOLGameMode::None, EOLGameState::Idle);
	OnSessionTimeChanged.Broadcast(SessionPastTime);
}

// ─── Bridge for AOLGameManager ──────────────────────────────────────────
// AOLGameManager runs gameplay in parallel with the legacy
// Classic/Dynamic/Chaos actors. These setters let it register the session
// with AOLMain so SessionAccumulatedScore, match_completed, and
// session_completed continue to work, and so the Bug #8 START guard
// (CurrentMode != None) passes during gameplay.

void AOLMain::BeginSession(EOLGameMode Mode)
{
	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Bridge] BeginSession: Mode=%s, bSessionActive=%d"),
		*UEnum::GetValueAsString(Mode), bSessionActive ? 1 : 0);

	// If no CRM session is open, initialize a local session now. Reuses
	// ResetSessionState so the Bug #7 10-min timer starts here too.
	// Otherwise CRM's session_created already did all of this — preserve it.
	if (!bSessionActive)
	{
		ResetSessionState();
	}

	// Drives Bug #8 START guard and HUD mode/state display.
	SetGameState(Mode, EOLGameState::Playing);
	
	// Add Session UnlockedLevels
}

/*
void AOLMain::BridgeOnLevelComplete(const FOLLevelResult& Result)
{
	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Bridge] OnLevelComplete: Mode=%s, Level=%d, Score=%d, Victory=%d"),
		*UEnum::GetValueAsString(Result.Mode), Result.Level, Result.FinalScore,
		Result.bVictory ? 1 : 0);

	AddCompletedLevel(Result); // adds to SessionAccumulatedScore (skips if !bVictory)
	SendLevelResultEvent(TEXT("match_completed"), Result);

	// Bug #7: timer expired during this level → finalize now (variant B).
	if (bSessionFinalizing)
	{
		UE_LOG(LogTemp, Warning,
			TEXT("[AOLMain::Bridge] Session was finalizing — ending now"));
		HandleSessionEnd(TEXT("time_expired"));
	}
}*/

void AOLMain::EndSession(const FString& Reason)
{
	UE_LOG(LogTemp, Warning,
		TEXT("[AOLMain::Bridge] EndSession: Reason=%s"), *Reason);
	HandleSessionEnd(Reason); // idempotent via bSessionCompletedSent
}

void AOLMain::SetUnlockedLevels(const EOLGameMode CurrentGameMode, int32 Level)
{
	if (int32* LevelRef = UnlockedLevels.Find(CurrentGameMode))
	{
		*LevelRef = Level;
	}
}

// ===== HUD STATE BROADCASTERS =====

void AOLMain::SetLives(int32 NewLives)
{
	if (CurrentLives == NewLives) return;
	CurrentLives = NewLives;
	OnLivesChanged.Broadcast(NewLives);
	UE_LOG(LogTemp, Warning, TEXT("[AOLMain::HUD] Lives -> %d"), NewLives);
}

void AOLMain::SetScore(int32 NewScore)
{
	if (CurrentScore == NewScore) return;
	CurrentScore = NewScore;
	OnScoreChanged.Broadcast(NewScore);
}

void AOLMain::SetRemainingSeconds(float Seconds)
{
	const int32 OldInt = FMath::FloorToInt(RemainingSeconds);
	const int32 NewInt = FMath::FloorToInt(Seconds);
	RemainingSeconds = Seconds;
	if (OldInt != NewInt)
	{
		OnTimeChanged.Broadcast(Seconds);
	}
}

void AOLMain::SetGameState(EOLGameMode Mode, EOLGameState State)
{
	if (CurrentMode == Mode && CurrentState == State) return;
	CurrentMode = Mode;
	CurrentState = State;
	OnStateChanged.Broadcast(Mode, State);

	const TCHAR* ModeName = TEXT("None");
	switch (Mode) {
		case EOLGameMode::Classic: ModeName = TEXT("Classic"); break;
		case EOLGameMode::Dynamic: ModeName = TEXT("Dynamic"); break;
		case EOLGameMode::Chaos:   ModeName = TEXT("Chaos");   break;
		default: break;
	}
	const TCHAR* StateName = TEXT("Idle");
	switch (State) {
		case EOLGameState::WaitingStart: StateName = TEXT("WaitingStart"); break;
		case EOLGameState::Countdown:    StateName = TEXT("Countdown");    break;
		case EOLGameState::Playing:      StateName = TEXT("Playing");      break;
		case EOLGameState::LevelEnded:   StateName = TEXT("LevelEnded");   break;
		default: break;
	}
	UE_LOG(LogTemp, Warning, TEXT("[AOLMain::HUD] State -> %s / %s"), ModeName, StateName);
}

void AOLMain::SetGameLevel(int32 Level)
{
	if (CurrentLevel == Level) return;
	CurrentLevel = Level;
	OnLevelStarted.Broadcast(CurrentMode, Level);
	UE_LOG(LogTemp, Warning, TEXT("[AOLMain::HUD] Level -> %d"), Level);
}
