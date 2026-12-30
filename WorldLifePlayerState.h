#pragma once
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "WorldLifePlayerState.generated.h"

UCLASS()
class WORLDLIFE_API AWorldLifePlayerState : public APlayerState
{
    GENERATED_BODY()
public:
    AWorldLifePlayerState();
    UPROPERTY(Replicated, BlueprintReadOnly, Category="WORLD LIFE|Economy")
    int64 Wallet = 500;
    UPROPERTY(Replicated, BlueprintReadOnly, Category="WORLD LIFE|Career")
    FName ProfessionId = TEXT("unemployed");
    UPROPERTY(Replicated, BlueprintReadOnly, Category="WORLD LIFE|Career")
    int32 Experience = 0;

    bool TrySpend(int64 Amount);
    void AddMoney(int64 Amount);
    void AddExperience(int32 Amount);

protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
};
