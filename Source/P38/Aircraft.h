// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Aircraft.generated.h"

class UBoxComponent;
class UStaticMeshCompoent;
class UCameraComponent;
class USpringArmComponent;
class UArrowComponent;
class UFloatingPawnMovement;
class ARocket;
class UInputAction;
struct FInputActionInstance;

UCLASS()
class P38_API AAircraft : public APawn
{
	GENERATED_BODY()

public:
	AAircraft();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:
	UFUNCTION()
	void AirControl(const FInputActionInstance& Instance);

	UFUNCTION()
	void Fire();

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<UBoxComponent> BoxCollision;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<UStaticMeshComponent> BodyMesh;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<UStaticMeshComponent> LeftPropellerMesh;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<UStaticMeshComponent> RightPropellerMesh;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<UCameraComponent> CameraComponent;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<UFloatingPawnMovement> FloatingPawnMovenet;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "Coponents")
	TObjectPtr<UArrowComponent> ArrowComponent;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Projectile")
	TSubclassOf<ARocket> RocketClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "InputAction")
	TObjectPtr<UInputAction> AirControlAction;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "InputAction")
	TObjectPtr<UInputAction> FireAction;
};
