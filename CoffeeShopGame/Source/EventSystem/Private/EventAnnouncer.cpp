#include "EventAnnouncer.h"
#include "EventSystemStructs.h"
#include "EventSubsystem.h"
#include "UObject/ScriptDelegates.h"

void AEventAnnouncer::InvokeEvent(FName Event, FDataContainer DataContainer)
{
    if (!this) return;

    FMulticastInlineDelegateProperty* DelegateProp = FindFProperty<FMulticastInlineDelegateProperty>(GetClass(), Event);

    if (DelegateProp)
    {
        FMulticastScriptDelegate* ScriptDelegate = DelegateProp->ContainerPtrToValuePtr<FMulticastScriptDelegate>(this);
        if (ScriptDelegate && ScriptDelegate->IsBound())
        {
            UFunction* Signature = DelegateProp->SignatureFunction;
            uint8* ParamsBuffer = (uint8*)FMemory_Alloca(Signature->ParmsSize);
            FMemory::Memzero(ParamsBuffer, Signature->ParmsSize);

            for (FProperty* Prop = Signature->PropertyLink; Prop; Prop = Prop->PropertyLinkNext)
            {
                if (Prop->HasAnyPropertyFlags(CPF_Parm))
                {
                    Prop->InitializeValue_InContainer(ParamsBuffer);

                    const double* MappedDoubleValue = DataContainer.Data.Find(Prop->GetFName());
                    if (MappedDoubleValue)
                    {
                           void* DestAddr = Prop->ContainerPtrToValuePtr<void>(ParamsBuffer);
                           Prop->CopySingleValue(DestAddr, MappedDoubleValue);
                    }
                }
            }
             
            ScriptDelegate->ProcessMulticastDelegate<UObject>(ParamsBuffer);

            for (FProperty* Prop = Signature->PropertyLink; Prop; Prop = Prop->PropertyLinkNext)
            {
                if (Prop->HasAnyPropertyFlags(CPF_Parm))
                {
                    Prop->DestroyValue_InContainer(ParamsBuffer);
                }
            }
        }
    }
}
