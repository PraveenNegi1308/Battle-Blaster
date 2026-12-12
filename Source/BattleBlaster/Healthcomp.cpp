// Fill out your copyright notice in the Description page of Project Settings.


#include "Healthcomp.h"

#include <Kismet/GameplayStatics.h>

// Sets default values for this component's properties
UHealthcomp::UHealthcomp()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UHealthcomp::BeginPlay()
{
	Super::BeginPlay();

	// ...
	Health = MaxHealth;

	GetOwner()->OnTakeAnyDamage.AddDynamic(this, &UHealthcomp::OnDamageTaken);

	AGameModeBase* GameMode = UGameplayStatics::GetGameMode(GetWorld());
	if (GameMode)
	{
		BattleBlasterGameMode = Cast<ABattleBlasterGameMode>(GameMode);
	}

}


// Called every frame
void UHealthcomp::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UHealthcomp::OnDamageTaken(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigateBy, AActor* DamageCauser)
{
	if (Damage > 0.0f)
	{
		Health -= Damage;

		if(Health <= 0.0f)
		{
		
				if (BattleBlasterGameMode)
				{
					BattleBlasterGameMode->ActorDied(DamagedActor);
				}
			
		}
		
	}
}

