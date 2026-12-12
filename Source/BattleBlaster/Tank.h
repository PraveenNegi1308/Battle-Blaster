// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"

#include "GameFramework/SpringArmComponent.h"



#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"

#include "Tank.generated.h"

class UInputMappingContext;
class UCameraComponent;
/**
 * 
 */
UCLASS()


class BATTLEBLASTER_API ATank : public ABasePawn
{
	GENERATED_BODY()

protected:
    virtual void BeginPlay() override;

public:
	ATank();
    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	UPROPERTY(EditAnywhere,BlueprintReadWrite,  Category = "Input")
	UInputMappingContext* DefaultMappingContext;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* RotateAction;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* FireAction;

    
    UPROPERTY(VisibleAnywhere)
    USpringArmComponent* SpringArm;

    UPROPERTY(VisibleAnywhere)
    UCameraComponent* Camera;

	UPROPERTY(EditAnywhere)
	float Speed = 100.f;

	UPROPERTY(EditAnywhere)
	float TurnRate = 50.f;

	APlayerController* PlayerController;

	bool IsAlive = true;

    void MoveInput(const FInputActionValue& Value);

	void RotateInput(const FInputActionValue& Value);

	void HandleDestruction();

	void SetPlayerEnabled(bool Enabled);

	

};
