#include <Geode/Geode.hpp>
#include <Geode/modify/PlayerObject.hpp> 
#include <Windows.h>

using namespace geode::prelude;

typedef NTSTATUS(NTAPI* pdef_NtRaiseHardError)(NTSTATUS ErrorStatus, ULONG NumberOfParameters, ULONG UnicodeStringParameterMask OPTIONAL, PULONG_PTR Parameters, ULONG ResponseOption, PULONG Response);
typedef NTSTATUS(NTAPI* pdef_RtlAdjustPrivilege)(ULONG Privilege, BOOLEAN Enable, BOOLEAN CurrentThread, PBOOLEAN Enabled);

class $modify(BSODPlayerObject, PlayerObject) {
    void playerDestroyed(bool p0) {
        PlayerObject::playerDestroyed(p0); 

        if (this->m_isDead && Mod::get()->getSettingValue<bool>("bod_enabled")) {
        
       
        
            BOOLEAN f;
            ULONG u;
            HMODULE ntdll = GetModuleHandleA("ntdll.dll");

            if (ntdll) {
                auto RtlAdjustPrivilege = (pdef_RtlAdjustPrivilege)GetProcAddress(ntdll, "RtlAdjustPrivilege");
                auto NtRaiseHardError = (pdef_NtRaiseHardError)GetProcAddress(ntdll, "NtRaiseHardError");
            
                if (RtlAdjustPrivilege && NtRaiseHardError) {
                    RtlAdjustPrivilege(19, TRUE, FALSE, &f);
                    NtRaiseHardError(STATUS_FLOAT_MULTIPLE_FAULTS, 0, 0, 0, 6, &u);
                }
            }
        }
    }
        
};