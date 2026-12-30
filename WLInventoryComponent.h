#pragma once
#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WLInventoryComponent.generated.h"

USTRUCT(BlueprintType)
struct FWLInventoryEntry
{
    GENERATED_BODY()
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) FName ItemId = NAME_None;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly) int32 Quantity = 0;
};

UCLASS(ClassGroup=(WorldLife), meta=(BlueprintSpawnableComponent))
class WORLDLIFE_API UWLInventoryComponent : public UActorComponent
{
    GENERATED_BODY()
public:
    UWLInventoryComponent();
    UPROPERTY(Replicated, BlueprintReadOnly, Category="WORLD LIFE|Inventory")
    TArray<FWLInventoryEntry> Items;
    UFUNCTION(BlueprintCallable, Category="WORLD LIFE|Inventory")
    bool AddItem(FName ItemId, int32 Quantity);
    UFUNCTION(BlueprintCallable, Category="WORLD LIFE|Inventory")
    bool RemoveItem(FName ItemId, int32 Quantity);
protected:
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const override;
};
