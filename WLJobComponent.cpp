#include "WLJobComponent.h"
UWLJobComponent::UWLJobComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    auto Add = [this](FName Id, const TCHAR* Name, int32 Salary, int32 Level)
    {
        FWLJobDefinition J; J.JobId=Id; J.DisplayName=FText::FromString(Name);
        J.BaseSalary=Salary; J.RequiredLevel=Level; AvailableJobs.Add(J);
    };
    Add("delivery", TEXT("Entregador"), 120, 1);
    Add("builder", TEXT("Construtor"), 180, 1);
    Add("mechanic", TEXT("Mecânico"), 200, 2);
    Add("paramedic", TEXT("Socorrista"), 220, 3);
    Add("police", TEXT("Policial"), 250, 3);
    Add("firefighter", TEXT("Bombeiro"), 250, 3);
    Add("doctor", TEXT("Médico"), 400, 5);
    Add("teacher", TEXT("Professor"), 230, 3);
}
bool UWLJobComponent::FindJob(FName Id, FWLJobDefinition& Out) const
{
    const FWLJobDefinition* Found = AvailableJobs.FindByPredicate(
        [&Id](const FWLJobDefinition& J){ return J.JobId == Id; });
    if (!Found) return false;
    Out = *Found; return true;
}
