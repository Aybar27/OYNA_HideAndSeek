#include "Systems/OLMusicComponent.h"

#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Systems/OLMain.h"

UOLMusicComponent::UOLMusicComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

	AudioComponent = CreateDefaultSubobject<UAudioComponent>("AudioComponent");
}

void UOLMusicComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UOLMusicComponent::BeginPlay()
{
	Super::BeginPlay();

	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (!IsValid(Main))
	{
		UE_LOG(LogTemp, Warning, TEXT("OLGameScreenWidget: AOLGameManager not found in world"));
		return;
	}
	
	Main->OnLaserHit	 .AddDynamic(this, &UOLMusicComponent::OnLaserHit);
	Main->OnStateChanged .AddDynamic(this, &UOLMusicComponent::OnStateChanged);
	Main->OnLevelComplete.AddDynamic(this, &UOLMusicComponent::OnLevelComplete);
	Main->OnGameOver	 .AddDynamic(this, &UOLMusicComponent::OnGameOver);
	
	//Main->OnLevelStarted.AddDynamic(this, &UOLMusicComponent::HandleLevelStarted);
}

void UOLMusicComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (IsValid(Main))
	{
		Main->OnLaserHit	 .RemoveDynamic(this, &UOLMusicComponent::OnLaserHit);
		Main->OnStateChanged .RemoveDynamic(this, &UOLMusicComponent::OnStateChanged);
		Main->OnLevelComplete.RemoveDynamic(this, &UOLMusicComponent::OnLevelComplete);
		Main->OnGameOver	 .RemoveDynamic(this, &UOLMusicComponent::OnGameOver);
	}
	
	if (AudioComponent)
	{
		//AudioComponent->OnAudioFinished.RemoveDynamic(this, &UOLMusicComponent::OnAudioFinished);
		AudioComponent->Stop();
		AudioComponent->SetSound(nullptr);
		AudioComponent->DestroyComponent();
	}
}

void UOLMusicComponent::OnLaserHit(int32 LaserID)
{
	if (!MusicDataAsset)
	{
		UE_LOG(LogTemp, Warning, TEXT("UOLMusicComponent: MusicDataAsset is Null"));
		return;
	}
	
	if (GetGameState() == EOLGameState::Playing)
	{
		PlaySound(MusicDataAsset->HPLostSound);
	}
}

void UOLMusicComponent::OnStateChanged(EOLGameMode Mode, EOLGameState State)
{
	if (!MusicDataAsset)
	{
		UE_LOG(LogTemp, Warning, TEXT("UOLMusicComponent: MusicDataAsset is Null"));
		return;
	}
	
	if (State == EOLGameState::WaitingStart)
	{
		PlaySound(MusicDataAsset->WaitingSound);
	}
	else if (State == EOLGameState::Countdown)
	{
		PlaySound(MusicDataAsset->CountdownSound);
	}
}

void UOLMusicComponent::OnLevelComplete(const FOLLevelResult& Result)
{
	if (!MusicDataAsset)
	{
		UE_LOG(LogTemp, Warning, TEXT("UOLMusicComponent: MusicDataAsset is Null"));
		return;
	}
	
	if (Result.bVictory)
	{
		PlaySound(MusicDataAsset->WinSound);
	}
	else
	{
		PlaySound(MusicDataAsset->LoseSound);
	}
}

void UOLMusicComponent::OnGameOver(const FOLLevelResult& Result)
{
	if (!MusicDataAsset)
	{
		UE_LOG(LogTemp, Warning, TEXT("UOLMusicComponent: MusicDataAsset is Null"));
		return;
	}
	
	if (!Result.bVictory)
	{
		PlaySound(MusicDataAsset->LoseSound);
	}
}

void UOLMusicComponent::PlaySound(USoundBase* Sound) const
{
	if (!AudioComponent)
	{
		UE_LOG(LogTemp, Warning, TEXT("UOLMusicComponent: AudioComponent is Null"));
		return;
	}
	
	if (!Sound)
	{
		UE_LOG(LogTemp, Warning, TEXT("UOLMusicComponent: Sound is Null"));
		return;
	}
	
	AudioComponent->Stop();
	AudioComponent->SetSound(Sound);
	AudioComponent->Play();
}

EOLGameState UOLMusicComponent::GetGameState() const
{
	const AOLMain* Main = Cast<AOLMain>(UGameplayStatics::GetActorOfClass(GetWorld(), AOLMain::StaticClass()));
	if (IsValid(Main))
	{
		return Main->GetCurrentState();
	}
	return EOLGameState::Idle;
}


