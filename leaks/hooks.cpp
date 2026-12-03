__int64 __fastcall (*oAstroLeakssC35)(__int64 a1, unsigned __int8 *a2, unsigned int a3);
__int64 __fastcall hAstroLeakssC35(__int64 a1, unsigned __int8 *a2, unsigned int a3) {
  return 0;
}

HOOK_LIB("libanogs.so", "0x22EF80", oAstroLeakssC35, hAstroLeakssC35); // case 35
