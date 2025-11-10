// Fill out your copyright notice in the Description page of Project Settings.


#include "Target.h"
#include "Kismet\GameplayStatics.h"

// Sets default values
ATarget::ATarget()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
}

// Called when the game starts or when spawned
void ATarget::BeginPlay()
{
	Super::BeginPlay();

	OnTakeAnyDamage.AddDynamic(this, &ATarget::ProcessTakeDamage);
}

// Called every frame
void ATarget::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


}

void ATarget::ProcessTakeDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	UE_LOG(LogTemp, Warning, TEXT("DamagedActor : '%s', Hit Me By '%f' Damage"), *DamagedActor->GetName(), Damage);

	UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), DestoryParticle, GetActorTransform());

	Destroy();
}

