#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WorldLifeGameMode.generated.h"

UCLASS()
class WORLDLIFE_API AWorldLifeGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    AWorldLifeGameMode();
    virtual void PreLogin(const FString& Options, const FString& Address,
        const FUniqueNetIdRepl& UniqueId, FString& ErrorMessage) override;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="WORLD LIFE|Server",
        meta=(ClampMin="1", ClampMax="50"))
    int32 MaxPlayersPerInstance = 50;
};
