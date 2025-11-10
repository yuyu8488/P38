// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameModeBase.h"
#include "Aircraft.h"
#include "MyPlayerController.h"

AMyGameModeBase::AMyGameModeBase()
{
	DefaultPawnClass = AAircraft::StaticClass();
	PlayerControllerClass = AMyPlayerController::StaticClass();
}

void AMyGameModeBase::BeginPlay()
{

}
