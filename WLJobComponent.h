#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WLJobComponent.generated.h"

USTRUCT(BlueprintType)
struct FWLJobDefinition
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FName JobId;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) FText DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 BaseSalary = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 RequiredLevel = 1;
};

UCLASS(ClassGroup=(WorldLife), meta=(BlueprintSpawnableComponent))
class WORLDLIFE_API UWLJobComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UWLJobComponent();
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="WORLD LIFE|Jobs")
    TArray<FWLJobDefinition> AvailableJobs;
    UFUNCTION(BlueprintCallable, Category="WORLD LIFE|Jobs")
    bool FindJob(FName JobId, FWLJobDefinition& OutJob) const;
};
