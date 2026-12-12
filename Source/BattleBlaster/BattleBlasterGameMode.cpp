// Fill out your copyright notice in the Description page of Project Settings.


#include "BattleBlasterGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Tower.h"
#include "BattleBlasterGameInstance.h"


void ABattleBlasterGameMode::BeginPlay()
{
	Super::BeginPlay();

	TArray<AActor*> Towers;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(), ATower::StaticClass(), Towers);

	TowerCount = Towers.Num();

	APawn* PlayerPawn =
		UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	Tank = Cast<ATank>(PlayerPawn);

	int32 LoopIndex = 0;

	while (LoopIndex < Towers.Num())
	{
		AActor* TowerActor = Towers[LoopIndex];

		if (TowerActor)
		{
			ATower* Tower = Cast<ATower>(TowerActor);

			if (Tower && Tank)
			{
				Tower->Tank = Tank;
			}
		}

		LoopIndex++;

	} // IMPORTANT: End the while loop here!


	// Create the widget OUTSIDE the while loop

	APlayerController* PlayerController =
		UGameplayStatics::GetPlayerController(GetWorld(), 0);

	if (PlayerController && ScreenMessageClass)
	{
		ScreenMessageWidget =
			CreateWidget<UScreenMessage>(
				PlayerController, ScreenMessageClass);

		if (ScreenMessageWidget)
		{
			ScreenMessageWidget->AddToViewport();

			ScreenMessageWidget->SetMessageText(
				TEXT("Get Ready!"));
		}
	}

	CountdownSeconds = CountdownDelay;

	GetWorldTimerManager().SetTimer(
		CountdownTimerHandle,
		this,
		&ABattleBlasterGameMode::OnCountdownTimerTimeOut,
		1.0f,
		true
	);
}

void ABattleBlasterGameMode::OnCountdownTimerTimeOut()
{
	CountdownSeconds-= 1;

	if (CountdownSeconds > 0)
	{
		ScreenMessageWidget->SetMessageText(FString::Printf(TEXT("%d"), CountdownSeconds));
	}
	else if (CountdownSeconds == 0)
	{
		ScreenMessageWidget->SetMessageText(TEXT("GO!"));
		Tank->SetPlayerEnabled(true);
	}
	else
	{
		GetWorldTimerManager().ClearTimer(CountdownTimerHandle);
		ScreenMessageWidget->SetVisibility(ESlateVisibility::Hidden);
	}
}


void ABattleBlasterGameMode::ActorDied(AActor* DeadActor)
{
	bool IsGameOver = false;
	

	if(DeadActor == Tank)
	{
		Tank->HandleDestruction();
		IsGameOver = true;
	}

	else {
			ATower* DestroyedTower = Cast<ATower>(DeadActor);
		    if(DestroyedTower)
		    {
			DestroyedTower->HandleDestruction();

			TowerCount--;

			if(TowerCount == 0)
			{
				IsGameOver = true;
				IsVictory = true;
				
			}
		}
	}

	if(IsGameOver)
	{
		FString GameOverString = IsVictory ? "Victory!" : "Defeat!";

		ScreenMessageWidget->SetMessageText(GameOverString);
		ScreenMessageWidget->SetVisibility(ESlateVisibility::Visible);
		
		FTimerHandle TimerHandle_GameOver;
		GetWorldTimerManager().SetTimer(TimerHandle_GameOver, this, 
			&ABattleBlasterGameMode::OnGameOverTimerTimeOut, GameOverDelay,false);
	}
}

void ABattleBlasterGameMode::OnGameOverTimerTimeOut()
{
	UGameInstance* GameInstance = GetGameInstance();
	if (GameInstance)
	{
		UBattleBlasterGameInstance* BattleBlasterGameInstance = Cast<UBattleBlasterGameInstance>(GameInstance);
		if(BattleBlasterGameInstance)
		{ 
			if (IsVictory)
			{
				BattleBlasterGameInstance->LoadNextLevel();
			}
			else
			{
				BattleBlasterGameInstance->RestartCurrentLevel();
			}
		}
		
	}
}

