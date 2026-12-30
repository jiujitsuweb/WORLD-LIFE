#include "WorldLifeCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"
#include "Net/UnrealNetwork.h"

AWorldLifeCharacter::AWorldLifeCharacter()
{
    PrimaryActorTick.bCanEverTick = false;
    bReplicates = true;
    SetReplicateMovement(true);
    PublicName = TEXT("NovoJogador");
    GetCharacterMovement()->MaxWalkSpeed = 450.0f;
}

void AWorldLifeCharacter::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    check(Input);
    Input->BindAxis("MoveForward", this, &AWorldLifeCharacter::MoveForward);
    Input->BindAxis("MoveRight", this, &AWorldLifeCharacter::MoveRight);
    Input->BindAxis("Turn", this, &AWorldLifeCharacter::Turn);
    Input->BindAxis("LookUp", this, &AWorldLifeCharacter::LookUp);
    Input->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
    Input->BindAction("Jump", IE_Released, this, &ACharacter::StopJumping);
}
void AWorldLifeCharacter::MoveForward(float V)
{
    if (Controller && !FMath::IsNearlyZero(V))
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::X), V);
}
void AWorldLifeCharacter::MoveRight(float V)
{
    if (Controller && !FMath::IsNearlyZero(V))
        AddMovementInput(FRotationMatrix(Controller->GetControlRotation()).GetUnitAxis(EAxis::Y), V);
}
void AWorldLifeCharacter::Turn(float V) { AddControllerYawInput(V); }
void AWorldLifeCharacter::LookUp(float V) { AddControllerPitchInput(V); }

void AWorldLifeCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(AWorldLifeCharacter, PublicName);
    DOREPLIFETIME(AWorldLifeCharacter, Level);
}
