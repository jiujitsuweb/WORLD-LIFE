#include "WorldLifePlayerState.h"
#include "Net/UnrealNetwork.h"

AWorldLifePlayerState::AWorldLifePlayerState() { bReplicates = true; }

bool AWorldLifePlayerState::TrySpend(int64 Amount)
{
    if (!HasAuthority() || Amount <= 0 || Wallet < Amount) return false;
    Wallet -= Amount;
    ForceNetUpdate();
    return true;
}
void AWorldLifePlayerState::AddMoney(int64 Amount)
{
    if (!HasAuthority() || Amount <= 0) return;
    Wallet = FMath::Min<int64>(Wallet + Amount, 2000000000000LL);
    ForceNetUpdate();
}
void AWorldLifePlayerState::AddExperience(int32 Amount)
{
    if (!HasAuthority() || Amount <= 0) return;
    Experience = FMath::Min(Experience + Amount, 2000000000);
    ForceNetUpdate();
}
void AWorldLifePlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(AWorldLifePlayerState, Wallet);
    DOREPLIFETIME(AWorldLifePlayerState, ProfessionId);
    DOREPLIFETIME(AWorldLifePlayerState, Experience);
}
