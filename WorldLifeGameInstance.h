#pragma once
#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "WorldLifeGameInstance.generated.h"
UCLASS()
class WORLDLIFE_API UWorldLifeGameInstance : public UGameInstance
{
    GENERATED_BODY()
public:
    UPROPERTY(BlueprintReadOnly, Category="WORLD LIFE")
    FString ProjectTitle = TEXT("WORLD LIFE");
    UPROPERTY(BlueprintReadOnly, Category="WORLD LIFE")
    FString ProjectVersion = TEXT("0.2.0-prototype");
};
