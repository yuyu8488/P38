// Fill out your copyright notice in the Description page of Project Settings.


#include "Aircraft.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Camera/CameraComponent.h"
#include "Rocket.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
//#include "Kismet/GameplayStatics.h"

// Sets default values
AAircraft::AAircraft()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;
	BoxCollision->SetBoxExtent(FVector(38.f, 53.f, 13.f));
	
	BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	BodyMesh->SetupAttachment(RootComponent);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Body(TEXT("/Script/Engine.StaticMesh'/Game/Meshes/SM_P38_Body.SM_P38_Body'"));
	if (SM_Body.Succeeded())
	{
		BodyMesh->SetStaticMesh(SM_Body.Object);
	}

	LeftPropellerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LeftPropeller"));
	LeftPropellerMesh->SetupAttachment(BodyMesh);
	LeftPropellerMesh->SetRelativeLocation(FVector(37.f, 21.f, 0.f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SM_Propeller(TEXT("/Script/Engine.StaticMesh'/Game/Meshes/SM_P38_Propeller.SM_P38_Propeller'"));
	if (SM_Propeller.Succeeded())
	{
		LeftPropellerMesh->SetStaticMesh(SM_Propeller.Object);
	}

	RightPropellerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RightPropeller"));
	RightPropellerMesh->SetupAttachment(BodyMesh);
	RightPropellerMesh->SetRelativeLocation(FVector(37.f, -21.f, 0.f));
	if (SM_Propeller.Succeeded())
	{
		RightPropellerMesh->SetStaticMesh(SM_Propeller.Object);
	}

	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->TargetArmLength = 150.f;
	SpringArmComponent->SocketOffset = FVector(0.f, 0.f, 50.f);
	SpringArmComponent->bDoCollisionTest = false;
	SpringArmComponent->bEnableCameraLag = true;

	CameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComponent->SetupAttachment(SpringArmComponent);

	ArrowComponent = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComponent"));
	ArrowComponent->SetupAttachment(RootComponent);
	ArrowComponent->SetRelativeLocation(FVector(20.f, 0.f, 0.f));

	FloatingPawnMovenet = CreateDefaultSubobject<UFloatingPawnMovement>(TEXT("FloatingComponent"));
	FloatingPawnMovenet->MaxSpeed = 1200.f;	
}

// Called when the game starts or when spawned
void AAircraft::BeginPlay()
{
	Super::BeginPlay();

}

// Called every frame
void AAircraft::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector ActorForward = GetActorForwardVector();
	AddMovementInput(ActorForward);

	LeftPropellerMesh->AddLocalRotation(FRotator(0.f, 0.f, 3600 * DeltaTime));
	RightPropellerMesh->AddLocalRotation(FRotator(0.f, 0.f, 3600 * DeltaTime));

}

// Called to bind functionality to input
void AAircraft::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(AirControlAction, ETriggerEvent::Triggered, this, &AAircraft::AirControl);
		EnhancedInput->BindAction(FireAction, ETriggerEvent::Triggered, this, &AAircraft::Fire);
	}
}

void AAircraft::AirControl(const FInputActionInstance& Instance)
{
	FVector3d Input = Instance.GetValue().Get<FVector3d>();

	float Roll = Input.X;
	float Pitch = Input.Y;
	float Yaw = Input.Z;
	
	FRotator Rotation = FRotator(
		Pitch * 50.f * GetWorld()->GetDeltaSeconds(),
		Yaw * 10.f * GetWorld()->GetDeltaSeconds(),
		Roll * 50.f * GetWorld()->GetDeltaSeconds());
	AddActorLocalRotation(Rotation);
}


void AAircraft::Fire()
{
	FTransform Transform = GetActorTransform();
	FActorSpawnParameters SpawnParams;
	GetWorld()->SpawnActor<ARocket>(RocketClass, Transform, SpawnParams);
}
