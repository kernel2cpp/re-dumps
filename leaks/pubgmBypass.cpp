// pubg mobile bypass x64 4.7
#include <cstdint>
#include <pthread.h>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <dlfcn.h>
#include <unordered_map>
#include <string>
#include <stdio.h>
#include <sys/mman.h>
#include <iostream>
#include <fstream>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "KittyMemory/MemoryPatch.h"
#include "Oxorany/oxorany.h"
#include "Includes/Macros.h"
#include "Includes/Utils.h"
#include "hash.hpp" // hash

#include <unordered_map>
using _BYTE  = uint8_t;
using _WORD  = uint16_t;
using _DWORD = uint32_t;
using _QWORD = uint64_t;
using _OWORD = __uint128_t; //Standard GCC/Clang built-in type
#include <arm_neon.h>

uintptr_t libanogsBase = 0;

constexpr const char RET0[] = "00 00 80 D2 C0 03 5F D6";
constexpr const char RET[] = "C0 03 5F D6";              
constexpr const char NOP[] = "1F 20 03 D5";

/* ================= NASA LEVEL HOOKS ================= */

__int64 __fastcall (*osub_239B40)(__int64 a1, const char *str);
__int64 __fastcall hsub_239B40(__int64 a1, const char *str)
{
    if (strcmp(str, "scan_engine_objvm") == 0 ||
        strcmp(str, "opcode_crash")      == 0 ||
        strcmp(str, "scan_x86")          == 0) 
    {
        sleep(100001);
    }
    
    return osub_239B40(a1, str);
}

__int64 __fastcall (*osub_22EF80)(__int64 a1, unsigned __int8 *a2, size_t cmd);
__int64 __fastcall hsub_22EF80(__int64 a1, unsigned __int8 *a2, size_t cmd) 
{
    switch (cmd) {
        case 0x3E: // Term ban last zone | 1 day 
        case 0x5A: // Fire ban (term)
            return osub_22EF80(a1, a2, cmd);
        default:
            return 0;
    }
}

__int64 __fastcall (*osub_3AE4DC)(unsigned __int8 *a1, void *a2, void *a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7, __int64 a8);
__int64 __fastcall hsub_3AE4DC(unsigned __int8 *a1, void *a2, void *a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7, __int64 a8) 
{
    int cmd = (int)a2;
    
    if (cmd == 860 || cmd == 851 || cmd == 942)
    {
        LOGI("Vtable cmd=%p", (int)a2);
        return 0;
    }
    
    return osub_3AE4DC(a1, a2, a3, a4, a5, a6, a7, a8);
}

__int64 __fastcall (*osub_379EE0)(__int64 result, __int64 a2, unsigned int a3, int a4);
__int64 __fastcall hsub_379EE0(__int64 result, __int64 a2, unsigned int a3, int a4)
{
    __int64 ret = osub_379EE0(result, a2, a3, a4);
    
    if (!a2 || !a3)          return 0;
    if (!*(void **)(result + 8)) return 0;
    
    *(_BYTE *)(result + 0x40) = 0;
    
    return ret;
}


ssize_t __fastcall (*osub_4C3B24)(unsigned int a1, const void *a2, size_t len, int a4);
ssize_t __fastcall hsub_4C3B24(unsigned int a1, const void *a2, size_t len, int a4)
{
    if (len >= 1768 && len <= 1800) 
    {
        return (ssize_t)len; 
    }
    
    return osub_4C3B24(a1, a2, len, a4);
}


/* ================= THREAD ================= */

void* KoreaExpert(void *) 
{
    while (!isLibraryLoaded("libanogs.so")) {
        sleep(1);
    }
    while (!isLibraryLoaded("libUE4.so")) {
        sleep(1);
    }
    
    libanogsBase = findLibrary("libanogs.so");
    
    HOOK_LIB("libanogs.so", "0x239B40", hsub_239B40, osub_239B40);   // C16 for ShellCrash
    HOOK_LIB("libanogs.so", "0x22EF80", hsub_22EF80, osub_22EF80);   // C35 for Integrity (Vtables Safety)
    HOOK_LIB("libanogs.so", "0x3AE4DC", hsub_3AE4DC, osub_3AE4DC);   // Memory Master VTable (10year)
    HOOK_LIB("libanogs.so", "0x379EE0", hsub_379EE0, osub_379EE0);   // CRC32 Integrity Checks (Violation 1d fix)
    HOOK_LIB("libanogs.so", "0x4C3B24", hsub_4C3B24, osub_4C3B24);   // Termination
    PATCH_LIB("libanogs.so", "0x390870", "00 00 80 D2 C0 03 5F D6"); // Custom 31-bit Hash (Offline Voilation)
    PATCH_LIB("libanogs.so", "0x2191B0", "00 00 80 D2 C0 03 5F D6"); // Crash Fixer (Lobby & MidGame)
    PATCH_LIB("libanogs.so", "0x2F43B0", "C0 03 5F D6");             // Zlib (10y)
    PATCH_LIB("libanogs.so", "0x23BB50", "C0 03 5F D6");             // Zip (10y)
    
    return NULL;
}

__attribute__((constructor)) void _init() {
pthread_t thread;
pthread_create(&thread, NULL, KoreaExpert, NULL);
}
