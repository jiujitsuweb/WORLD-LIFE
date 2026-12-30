#include "WorldLifeGameMode.h"

AWorldLifeGameMode::AWorldLifeGameMode()
{
    bUseSeamlessTravel = true;
}

void AWorldLifeGameMode::PreLogin(const FString& Options, const FString& Address,
    const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage)
{
    Super::PreLogin(Options, Address, UniqueId, ErrorMessage);
    if (!ErrorMessage.IsEmpty()) return;

    // GameMode existe apenas no servidor. O matchmaking externo também deve
    // reservar vagas antes de entregar o endereço da sessão.
    if (GetNumPlayers() >= MaxPlayersPerInstance)
        ErrorMessage = TEXT("Servidor cheio. Escolha outra sala.");
}
