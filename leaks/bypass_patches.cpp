PATCH_LIB("libanogs.so", "0x33D278", "00 00 80 D2 C0 03 5F D6"); // cmd
PATCH_LIB("libanogs.so", "0x489764", "C0 03 5F D6"); // mktime
PATCH_LIB("libanogs.so", "0x1D9104", "00 00 80 D2 C0 03 5F D6"); // AnoSDKGetReportData
PATCH_LIB("libanogs.so", "0x1D9670", "C0 03 5F D6"); // AnoSDKDelReportData
