#include "Rocket.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"

ARocket::ARocket()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	SetRootComponent(BoxCollision);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RocketMesh"));
	MeshComponent->SetupAttachment(RootComponent);

	ProjectilMovementCompoenent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectilMovementCompoenent->InitialSpeed = 1000.f;
	ProjectilMovementCompoenent->MaxSpeed = 1500.f;
	ProjectilMovementCompoenent->ProjectileGravityScale = 0.f;
}

void ARocket::BeginPlay()
{
	Super::BeginPlay();

	SetLifeSpan(3.f);

	OnActorBeginOverlap.AddDynamic(this, &ARocket::ProcessActorBeginOverlap);
}

void ARocket::ProcessActorBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	UE_LOG(LogTemp, Warning, TEXT("Rocket Hit"));
	
	UGameplayStatics::ApplyDamage(OtherActor, 10.f, UGameplayStatics::GetPlayerController(GetWorld(), 0), this, nullptr);
}

void ARocket::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARocket::Timeout()
{
	UE_LOG(LogTemp, Warning, TEXT("Destoryed"));
	Destroy();
}
