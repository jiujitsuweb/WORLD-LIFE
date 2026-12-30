#include "WLInventoryComponent.h"
#include "Net/UnrealNetwork.h"

UWLInventoryComponent::UWLInventoryComponent() { SetIsReplicatedByDefault(true); }

bool UWLInventoryComponent::AddItem(FName Id, int32 Qty)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || Id.IsNone() || Qty <= 0) return false;
    for (FWLInventoryEntry& E : Items)
        if (E.ItemId == Id) { E.Quantity += Qty; return true; }
    FWLInventoryEntry NewEntry; NewEntry.ItemId = Id; NewEntry.Quantity = Qty;
    Items.Add(NewEntry); return true;
}
bool UWLInventoryComponent::RemoveItem(FName Id, int32 Qty)
{
    if (!GetOwner() || !GetOwner()->HasAuthority() || Id.IsNone() || Qty <= 0) return false;
    for (int32 I = 0; I < Items.Num(); ++I)
    {
        if (Items[I].ItemId != Id) continue;
        if (Items[I].Quantity < Qty) return false;
        Items[I].Quantity -= Qty;
        if (Items[I].Quantity == 0) Items.RemoveAt(I);
        return true;
    }
    return false;
}
void UWLInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& Out) const
{
    Super::GetLifetimeReplicatedProps(Out);
    DOREPLIFETIME(UWLInventoryComponent, Items);
}
