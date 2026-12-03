__int64 (*o_sub_367F08)(__int64 a1, __int64 a2, __int64 a3) = 0;
__int64 h_sub_367F08(__int64 a1, __int64 a2, __int64 a3) { return 1LL; }

__int64 (*o_sub_3664D8)(__int64 a1, __int64 a2) = 0;
__int64 h_sub_3664D8(__int64 a1, __int64 a2) { return 1LL; }

__int64 (*o_sub_381178)(__int64 a1, __int64 a2, __int64 a3, __int64 a4) = 0;
__int64 h_sub_381178(__int64 a1, __int64 a2, __int64 a3, __int64 a4) { return 0LL; }

__int64 (*o_sub_38A854)() = 0;
__int64 h_sub_38A854() { return 0LL; }

/* section-hash source (sub_390414/sub_39094C -> sub_3853CC): return the section
   bytes read from the on-disk file (a1+256 is the resolved path; sh_addr==sh_offset
   for this lib), so the section hash equals the original. Only two callers, both
   section-hash paths. */
__int64 (*o_sub_3853CC)(__int64 a1, __int64 a2, void **a3, unsigned int *a4) = 0;
__int64 h_sub_3853CC(__int64 a1, __int64 a2, void **a3, unsigned int *a4)
{
    int is64;
    unsigned int size;
    unsigned long long off;
    int fd;
    void *buf;
    long n;

    if ( !a1 || !a2 || !a3 || !a4 )
        return o_sub_3853CC(a1, a2, a3, a4);
    is64 = *(unsigned char *)(a1 + 528) & 1;
    size = is64 ? *(unsigned int *)(a2 + 32) : *(unsigned int *)(a2 + 20);
    off = is64 ? *(unsigned long long *)(a2 + 24) : *(unsigned int *)(a2 + 16);
    fd = open((const char *)(a1 + 256), 0);
    if ( fd < 0 )
        return o_sub_3853CC(a1, a2, a3, a4);
    buf = malloc(size);
    if ( !buf )
    {
        close(fd);
        return o_sub_3853CC(a1, a2, a3, a4);
    }
    n = pread(fd, buf, size, off);
    close(fd);
    if ( n != (long)size )
    {
        free(buf);
        return o_sub_3853CC(a1, a2, a3, a4);
    }
    *a3 = buf;
    *a4 = size;
    return 0LL;
}

__int64 (*o_sub_383644)(__int64 a1, const char *a2, const char *a3) = 0;
__int64 h_sub_383644(__int64 a1, const char *a2, const char *a3) { return 0LL; }

/* CRC / memory hashes -> 0.
   sub_3379F0/sub_33DC58/sub_340968 RESTORE original bytes (sub_388984/sub_3404E0)
   before hashing, so the hash is self-consistent; injecting a third value (e.g. an
   independently computed file hash) desyncs it -> detection. Return 0, the neutral
   "skip/clean" value (proven reference: mov x0,#0; ret at 0x3379F0/0x340968). */
__int64 (*o_sub_3379F0)(const void *a1, unsigned int a2) = 0;
__int64 h_sub_3379F0(const void *a1, unsigned int a2) { return 0LL; }

__int64 (*o_sub_33DC58)(__int64 a1, unsigned int a2, unsigned int a3) = 0;
__int64 h_sub_33DC58(__int64 a1, unsigned int a2, unsigned int a3) { return 0LL; }

__int64 (*o_sub_340968)(char *a1, int a2) = 0;
__int64 h_sub_340968(char *a1, int a2) { return 0LL; }

/* 0x3A847C: same hash loop as sub_3379F0 ((i&1)?<<11:<<7). Neutral "skip" = 0. */
__int64 (*o_sub_3A847C)(unsigned char *a1, unsigned int a2) = 0;
__int64 h_sub_3A847C(unsigned char *a1, unsigned int a2) { return 0LL; }

/* 0x1D2E20: default dispatch-table target. Returning 0 for EVERY command
   disabled the SDK's own protocol handlers (cmd 18-22, 44, 50, 53, 71, 81,
   83 and 84 — the 28-byte stats/heartbeat path), so the server-side session
   could starve and terminate us. Neutralise only cmd 56 (ms_va gate path,
   the reason this hook exists) and pass everything else to the original. */
__int64 (*o_sub_1D2E20)(int a1, __int64 a2, void *a3, unsigned long long a4, __int64 *a5) = 0;
__int64 h_sub_1D2E20(int a1, __int64 a2, void *a3, unsigned long long a4, __int64 *a5)
{
    if ( a1 == 56 )
        return 0LL;
    if ( o_sub_1D2E20 )
        return o_sub_1D2E20(a1, a2, a3, a4, a5);
    return 0LL;
}

/* 0x1C6B94: case 16 (void). Telemetry/report path, no fatal calls; skip = crash fix. */
void (*o_sub_1C6B94)() = 0;
void h_sub_1C6B94() { }

__int64 (*o_engine)(int a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5) = 0;
__int64 h_engine(int a1, __int64 a2, __int64 a3, __int64 a4, __int64 a5)
{
    if ( a1 == 10 )                     /* cmd 10 = emulator name; 0 = not emulator */
    {
        if ( a3 && a4 > 0 )
            *(char *)a3 = 0;
        return 0;
    }
    if ( o_engine )
        return o_engine(a1, a2, a3, a4, a5);
    return -1;
}
HOOK_LIB("libanogs.so", "0x1C90FC", h_engine, o_engine);
HOOK_LIB("libanogs.so", "0x367F08", h_sub_367F08, o_sub_367F08);
HOOK_LIB("libanogs.so", "0x3664D8", h_sub_3664D8, o_sub_3664D8);
HOOK_LIB("libanogs.so", "0x381178", h_sub_381178, o_sub_381178);
HOOK_LIB("libanogs.so", "0x38A854", h_sub_38A854, o_sub_38A854);
HOOK_LIB("libanogs.so", "0x3853CC", h_sub_3853CC, o_sub_3853CC);
HOOK_LIB("libanogs.so", "0x383644", h_sub_383644, o_sub_383644);
HOOK_LIB("libanogs.so", "0x3379F0", h_sub_3379F0, o_sub_3379F0);
HOOK_LIB("libanogs.so", "0x33DC58", h_sub_33DC58, o_sub_33DC58);
HOOK_LIB("libanogs.so", "0x340968", h_sub_340968, o_sub_340968);
HOOK_LIB("libanogs.so", "0x3A847C", h_sub_3A847C, o_sub_3A847C);
HOOK_LIB("libanogs.so", "0x1D2E20", h_sub_1D2E20, o_sub_1D2E20);
HOOK_LIB("libanogs.so", "0x1C6B94", h_sub_1C6B94, o_sub_1C6B94);

/* Offline 10-year ban (emulator/virtual-device detection). Chain: state
   sub_29C1F4 -> sub_29EBE4 (scans sysfs: decrypted strings "/sys/dev/char/%d:0"
   and "../../devices/virtual/", builds a list of virtual devices seen since
   boot, keeps records with `record_ts >= v29 + 30`) -> sub_29EF04 (reference
   time = time(0) + SystemClock.elapsedRealtime()/-1000, exactly ONE caller =
   sub_29EBE4). Force v29 to a far-future epoch so no record qualifies: the list
   becomes empty and the state takes the "clean" branch (v5=5) instead of the
   emulator branch (v5=12). */
__int64 (*o_sub_29EF04)() = 0;
__int64 h_sub_29EF04() { return 9999999999LL; }
HOOK_LIB("libanogs.so", "0x29EF04", h_sub_29EF04, o_sub_29EF04);

/* Root / bootloader-unlock detection (10-year ban trigger). sub_2C93DC
   (vtable 0x524A38) checks sub_201FC0(a1+40), sub_2B5C60 (+74 flag) and
   sub_2C94F8; on a hit it raises sub_1F565C(2, reason) and the is_unlock
   report sub_4DC8F0(..., 1, reason). Skip the detector: flags +80/+81 stay 0,
   the same state a clean device produces, and no report is built. */
__int64 (*o_sub_2C93DC)(__int64 a1) = 0;
__int64 h_sub_2C93DC(__int64 a1) { return 0LL; }
HOOK_LIB("libanogs.so", "0x2C93DC", h_sub_2C93DC, o_sub_2C93DC);

/* ts2_timejudge (vtable 0x523538, entry 0x2640B8 -> body 0x2640C0). Decrypts
   "ts2"/"ts2_alert"/"self_sys" (XOR 0xFC), compares the wall clock against
   clock_gettime and raises sub_1F5CDC (alert type 0x400002333) on a tamper or
   attunlock2 hit. Skip the entry: no alert, no report, the scheduler still
   gets a normal return. */
__int64 (*o_sub_2640B8)(__int64 a1) = 0;
__int64 h_sub_2640B8(__int64 a1) { return 0LL; }
HOOK_LIB("libanogs.so", "0x2640B8", h_sub_2640B8, o_sub_2640B8);

/* Offline ban termination (10-year and 1-day). sub_1CB89C is the flattened
   state machine fed by the three ban-event sources (sub_1CD9B8, sub_1CDFC0,
   sub_1DE1A4 type 16). It sets byte_56DEA4, invokes the event callback
   (sub_1DDFA8) and reaches the getpid()+kill(pid,9) state. Only these three
   callers exist, so skipping the handler ignores every ban event: no flag,
   no callback, no kill. */
__int64 (*o_sub_1CB89C)(__int64 a1) = 0;
__int64 h_sub_1CB89C(__int64 a1) { return 0LL; }
HOOK_LIB("libanogs.so", "0x1CB89C", h_sub_1CB89C, o_sub_1CB89C);

/* The real 10-year trigger, at the bottom: VirtualApp / virtual-container
   detection (the "vap" family). sub_292898 checks /dev/virtpipe-sec, reads
   /proc/<pid>/cmdline and /proc/<pid> of the container processes, matches
   com.tencent.mm / com.tencent.mobileqq / com.google and reports "vap_2.5"
   (config keys "bad_sc", "cls_vap", "va_mps"). It has no direct callers
   (invoked through a tick/pointer), so patch the entry. Every vap report
   (sub_292C28, sub_292CD4, sub_292D5C, sub_292DD4, sub_2935A8, ...) lives
   inside it, so one hook silences them all. */
__int64 (*o_sub_292898)(__int64 a1) = 0;
__int64 h_sub_292898(__int64 a1) { return 0LL; }
HOOK_LIB("libanogs.so", "0x292898", h_sub_292898, o_sub_292898);

/* Config-MAC verifier behind the "bad_sc" report: returns true when the
   signed config list is missing/mismatched. With the config inflate broken
   the MAC root is empty -> true, which would fire the "vap_2.5" report even
   without a virtual container. Force "config is good". */
__int64 (*o_sub_4C4320)(void) = 0;
__int64 h_sub_4C4320(void) { return 0LL; }
HOOK_LIB("libanogs.so", "0x4C4320", h_sub_4C4320, o_sub_4C4320);

/* Java-level virtual-app check: goes through ActivityThread.currentActivityThread
   -> mInstrumentation -> getClassLoader -> loadClass and caches the verdict in
   byte_56EAE8/byte_56EAE9. 1 = environment is trusted. It gates the vap reports
   (sub_292C28, sub_2943F4 -> sub_2944E8), the ScanVirApp branch (sub_27E768) and
   the config-repair paths (sub_27D970/sub_27DA9C). Force "trusted". */
__int64 (*o_sub_295950)(__int64 a1, char a2) = 0;
__int64 h_sub_295950(__int64 a1, char a2) { return 1LL; }
HOOK_LIB("libanogs.so", "0x295950", h_sub_295950, o_sub_295950);

/* ScanVirApp switch (config 52327, vtable 0x523E18 slot +0x10) of the virtual-app
   package scanner. The scanner looks for com.vmos / com.pspace / com.excelliance /
   cn.v8box / com.yiqiang. Return "scan off" and keep the object state it sets. */
__int64 (*o_sub_27D558)(__int64 a1) = 0;
__int64 h_sub_27D558(__int64 a1) { *(char *)(a1 + 8) = 1; return 0LL; }
HOOK_LIB("libanogs.so", "0x27D558", h_sub_27D558, o_sub_27D558);

/* Config getter (w.txt working-cheat hook). sub_239B40(a1, key, default,
   use_default) is the SDK's config lookup behind vtable slot 0x52c7a8: every
   detection flag is read through it ("bad_sc"/"cls_vap"/"tap_cls"/
   "ScanVirApp" for the vap family, the cmdline filters "ava_filt"/
   "ava_pre_filt", "simu_vap"/"va_mps" for virtual-app packages). "ms_va" is
   the cmd56 gate (handler 0x1C92CC): gate off -> 0x1C9A10 -> sub_1D2E20
   (already hooked to return 0) -> clean epilogue, so the inline-hook opcode
   scan never runs and the engine still gets a 0 result. The fake-token
   module (0x2D5A98..0x2D9A70) reads "FakeToken"/"force_fake_token"/"ft_oaid"/
   "fake_token_androidid"/"fake_token_sensor"/"Fake_Token_TDM_info": each is
   tbz-checked (0 = skip) or, for FakeToken, 0 branches to the epilogue
   (0x2D5C0C); force_fake_token=0 early-returns 0x2D5888 and its only
   ungated path just writes a local singleton (0x4D73B4/0x4D76E4).
   "gcloud_connector" gates cmd47's task (sub_4D1B08, single caller; tbz ->
   skip), and "tdm_report" gates the TDM COREREPORT submit sub_4D3388
   (type 2004 via GCloudCore, "TSSConnectionCount"/"tss_connect_count"
   payload; tbz -> skip). Return 0 for exactly those keys and the real
   config value for everything else. */
static int anogs_key_eq(const char *a, const char *b)
{
    while ( *a && *a == *b ) { ++a; ++b; }
    return *a == *b;
}
__int64 (*o_sub_239B40)(__int64 a1, const char *a2, char a3, char a4) = 0;
__int64 h_sub_239B40(__int64 a1, const char *a2, char a3, char a4)
{
    static const char *allow[] = { "ano_ignore_detect", 0 };
    static const char *deny[] = { "bad_sc", "cls_vap", "tap_cls", "ScanVirApp",
                                  "ava_filt", "ava_pre_filt", "simu_vap", "va_mps",
                                  "ms_va",
                                  "FakeToken", "force_fake_token", "ft_oaid",
                                  "fake_token_androidid", "fake_token_sensor",
                                  "Fake_Token_TDM_info",
                                  "gcloud_connector", "tdm_report", 0 };
    int i;
    if ( a2 )
    {
        /* SDK kill switch: filter 0x2AE140 (called from the scan/report
           pipeline 0x2AC018) skips every detection record whose flag
           record+0x204 == 1 when this config is true. Default is 0. */
        for ( i = 0; allow[i]; ++i )
            if ( anogs_key_eq(a2, allow[i]) )
                return 1LL;
        for ( i = 0; deny[i]; ++i )
            if ( anogs_key_eq(a2, deny[i]) )
                return 0LL;
    }
    return o_sub_239B40(a1, a2, a3, a4);
}
HOOK_LIB("libanogs.so", "0x239B40", h_sub_239B40, o_sub_239B40);

/* Report/upload pipeline (w.txt working-cheat patches). sub_36AB68 serialises
   every outgoing anti-cheat message and writes it through sub_379EE0
   (channel 10 = report); the caller ignores the write result, so returning 0
   silently drops the message. sub_46DD94 is the session-start log/state
   (sets *(a1+10)=3); the cheat replaces it with `mov x0,#0; ret` = return 0. */
__int64 (*o_sub_379EE0)(__int64 a1, __int64 a2, unsigned int a3, int a4) = 0;
__int64 h_sub_379EE0(__int64 a1, __int64 a2, unsigned int a3, int a4) { return 0LL; }
HOOK_LIB("libanogs.so", "0x379EE0", h_sub_379EE0, o_sub_379EE0);

__int64 (*o_sub_46DD94)(__int64 a1, int a2) = 0;
__int64 h_sub_46DD94(__int64 a1, int a2) { return 0LL; }
HOOK_LIB("libanogs.so", "0x46DD94", h_sub_46DD94, o_sub_46DD94);

/* Java scan-engine wrapper (w.txt working-cheat hook). sub_22C1CC decrypts
   "scan_engine_objvm" (unk_93E83, rolling XOR 0xE5+i) into a LOCAL stack
   buffer and dispatches into the Java scan-engine call with (buf, 0xFF,
   &out). The plaintext never touches a global, so skipping it cannot desync
   any shared state; the caller zeroes buf/out before the call and treats
   0 as "scan completed" -> an empty (clean) scan result. */
__int64 (*o_sub_22C1CC)(__int64 a1, __int64 a2, unsigned long long a3) = 0;
__int64 h_sub_22C1CC(__int64 a1, __int64 a2, unsigned long long a3) { return 0LL; }
HOOK_LIB("libanogs.so", "0x22C1CC", h_sub_22C1CC, o_sub_22C1CC);

/* Periodic VM-image telemetry (ACE tick -> report senders). sub_1F8DB8 is
   report#1: builds a 1648-byte frame (tag 0x135012A, 64B payload, scan
   digest string) and sends it over UDP via sub_20BF84 -> sendto. sub_1F8E98
   is report#2: builds a 1656-byte frame with the VM registry state
   ("cs:%08x/%08x,ob:%s", keys "vm_main.img"/"vm_x_task.img") and sends it
   over the reliable channel via netobj vtable[28/29] -> sub_2130E4 type 9
   -> sub_4DDF10 -> sendto. Both are fire-and-forget beacons from the tick
   (0x219FF0/0x21A020, every N ticks); callers ignore the result. Return 0
   skips frame build and send. */
__int64 (*o_sub_1F8DB8)(__int64 a1, __int64 a2) = 0;
__int64 h_sub_1F8DB8(__int64 a1, __int64 a2) { return 0LL; }
HOOK_LIB("libanogs.so", "0x1F8DB8", h_sub_1F8DB8, o_sub_1F8DB8);

__int64 (*o_sub_1F8E98)(__int64 a1, __int64 a2) = 0;
__int64 h_sub_1F8E98(__int64 a1, __int64 a2) { return 0LL; }
HOOK_LIB("libanogs.so", "0x1F8E98", h_sub_1F8E98, o_sub_1F8E98);

/* Detection-event name/desc payload builder. sub_381CE8 formats
   "name=%s|desc=%s" (fmt strings at 0x93923/0x95BBC/0x9213E) into the report
   object; its 20+ callers (0x3820C0-0x3830C4) pass the event names, e.g.
   "ms_data_crc" / "mrpcs_data_crc_error". Return 0 with both strings present
   leaves the name/desc empty; callers ignore the result. */
__int64 (*o_sub_381CE8)(__int64 a1, const char *a2, const char *a3) = 0;
__int64 h_sub_381CE8(__int64 a1, const char *a2, const char *a3)
{
    if ( a2 && a3 )
        return 0LL;
    return o_sub_381CE8(a1, a2, a3);
}
HOOK_LIB("libanogs.so", "0x381CE8", h_sub_381CE8, o_sub_381CE8);

/* SDK->game callback dispatcher (w.txt working-cheat hook). sub_3AE4DC is
   the giant switch (0x3AE4DC-0x3B192C) over command ids 0x301-0x4FF with
   (id%10)==0; each case invokes the game-provided callback vtable
   (*(sdk+88)+8) to collect data for the report. Return 0 = "no data" (the
   function's own default result for unknown ids); command-dispatcher callers
   ignore the result, the qword_54A798 VAP caller consumes it as data. */
__int64 (*o_sub_3AE4DC)(__int64 a1, __int64 a2, char a3, double a4) = 0;
__int64 h_sub_3AE4DC(__int64 a1, __int64 a2, char a3, double a4) { return 0LL; }
HOOK_LIB("libanogs.so", "0x3AE4DC", h_sub_3AE4DC, o_sub_3AE4DC);

/* Inbound message processor (w.txt working-cheat hook). sub_22EF80 validates
   a 1001..2000-byte message (first byte > 0x10), copies it into the SDK
   buffer and tail-jumps into the never-returning state machine sub_22F630
   (which decrypts config keys "enc_r3"/"force_r2", rolling XOR 0xC5). The
   natural failure return is -1; wrappers 0x22F268/0x22F360 pass it through. */
__int64 (*o_sub_22EF80)(__int64 a1, unsigned char *a2, unsigned int a3) = 0;
__int64 h_sub_22EF80(__int64 a1, unsigned char *a2, unsigned int a3) { return -1LL; }
HOOK_LIB("libanogs.so", "0x22EF80", h_sub_22EF80, o_sub_22EF80);

/* AnoSDKInit/AnoSDKInitEx receive the init result code from the game. The
   normal code is 8888 (sub_4CF7A8 self-inits with it); any ban code
   (10-year / 1-day) drives sub_1CD9B8/sub_1CDFC0 -> sub_1CB89C -> kill.
   Force the success code so the SDK initializes normally and the ban
   branch is never taken. Both are exported ANO symbols called by the game. */
__int64 (*o_AnoSDKInit)(__int64 result) = 0;
__int64 h_AnoSDKInit(__int64 result) { return o_AnoSDKInit(8888LL); }
HOOK_LIB("libanogs.so", "0x1D73FC", h_AnoSDKInit, o_AnoSDKInit);

__int64 (*o_AnoSDKInitEx)(__int64 a1, const char *a2) = 0;
__int64 h_AnoSDKInitEx(__int64 a1, const char *a2) { return 8888LL; }
HOOK_LIB("libanogs.so", "0x1D7728", h_AnoSDKInitEx, o_AnoSDKInitEx);

/* Game-side report pull (reference point "report - report Delete"). The game
   resolves AnoSDKGetReportData* by name via dlsym and forwards whatever the
   SDK returns (queued detection events, server verdicts) over its own
   channel; the SDK-side drain hook 0x379EE0 never sees that path. The
   exports return a queue-element pointer (inner 0x1C5BD8: config manager
   0x20034C + vtable[184], result [sp+8]); NULL is the same value an empty
   queue produces, so the game has nothing to forward and the temp-ban
   verdict is never consumed. */
__int64 (*o_AnoGetReportData)() = 0;
__int64 h_AnoGetReportData() { return 0LL; }
HOOK_LIB("libanogs.so", "0x1D9104", h_AnoGetReportData, o_AnoGetReportData);

__int64 (*o_AnoGetReportData2)() = 0;
__int64 h_AnoGetReportData2() { return 0LL; }
HOOK_LIB("libanogs.so", "0x1DB4B4", h_AnoGetReportData2, o_AnoGetReportData2);

__int64 (*o_AnoGetReportData3)() = 0;
__int64 h_AnoGetReportData3() { return 0LL; }
HOOK_LIB("libanogs.so", "0x1DB520", h_AnoGetReportData3, o_AnoGetReportData3);

__int64 (*o_AnoGetReportData4)() = 0;
__int64 h_AnoGetReportData4() { return 0LL; }
HOOK_LIB("libanogs.so", "0x1DBBAC", h_AnoGetReportData4, o_AnoGetReportData4);

/* Safety net: the SDK also terminates with kill(getpid(), SIGKILL=9) from
   other paths (sub_2A485C emulator exit, sub_2AB40C fatal-with-message,
   sub_4C3FEC self-integrity). Ignore self-kills only; kills aimed at other
   pids (anti-debug teardown) still go through. */
int (*o_kill)(int pid, int sig) = 0;
int h_kill(int pid, int sig)
{
    if ( pid == getpid() )
        return 0;
    return o_kill(pid, sig);
}
HOOK_LIB("libanogs.so", "0x51D5F0", h_kill, o_kill);

/* --- SDK time fix (reference: "mktime // Termination ban fix (10-30 min)",
   "gmtime // Time crash fix (year/month/sec issues)"). In libanogs the only
   mktime user is the packed ban-time parser (0x489764 <- 0x48D984) and the
   only gmtime user is the packed-timer encoder (0x48E608 <- 0x491Cxx);
   libanort mktime has a single caller too (0x1608A8). Clamping future
   results to "now" makes a temporary ban look already expired while past
   dates (zip timestamps, report dates) stay untouched. The UE4 PLT time
   hooks are NOT restored: they hung the game. */
static time_t anogs_now(void)
{
    struct timeval tv;
    if ( gettimeofday(&tv, 0) == 0 )
        return tv.tv_sec;
    return time(0);
}

static time_t (*o_mktime_anogs)(struct tm *) = 0;
static time_t h_mktime_anogs(struct tm *tm)
{
    time_t r = o_mktime_anogs(tm);
    time_t now = anogs_now();
    if ( r > now )
        return now;
    return r;
}
HOOK_LIB("libanogs.so", "0x51E030", h_mktime_anogs, o_mktime_anogs);

static struct tm *(*o_gmtime_anogs)(const time_t *) = 0;
static struct tm *h_gmtime_anogs(const time_t *t)
{
    static struct tm fallback;
    struct tm *r = o_gmtime_anogs(t);
    if ( !r )
    {
        memset(&fallback, 0, sizeof(fallback));
        fallback.tm_year = 70;
        fallback.tm_mday = 1;
        return &fallback;
    }
    if ( r->tm_sec < 0 || r->tm_sec > 60 ) r->tm_sec = 0;
    if ( r->tm_min < 0 || r->tm_min > 59 ) r->tm_min = 0;
    if ( r->tm_hour < 0 || r->tm_hour > 23 ) r->tm_hour = 0;
    if ( r->tm_mday < 1 || r->tm_mday > 31 ) r->tm_mday = 1;
    if ( r->tm_mon < 0 || r->tm_mon > 11 ) r->tm_mon = 0;
    if ( r->tm_year < 70 || r->tm_year > 8099 ) r->tm_year = 70;
    return r;
}
HOOK_LIB("libanogs.so", "0x51E050", h_gmtime_anogs, o_gmtime_anogs);

static time_t (*o_mktime_anort)(struct tm *) = 0;
static time_t h_mktime_anort(struct tm *tm)
{
    time_t r = o_mktime_anort(tm);
    time_t now = anogs_now();
    if ( r > now )
        return now;
    return r;
}
HOOK_LIB("libanort.so", "0x184230", h_mktime_anort, o_mktime_anort);

/* --- raw byte patches (v4.7 reference points) ----------------------------
   User addresses are INSIDE functions (objdump), so patch the control instr:
   Vtable (user 0x28CF0C): inside sub_28CEA0. The fail path sets local=-1 and
   returns -1 via cbnz w0 @0x28CF04. NOP it so flow always falls through to the
   clean block (local=0, byte_56EA0C=1, return 0); body/side-effects preserved.
   Crash fix lobby/game (user 0x2190A0): `bl 0x2191b0` is a flattened check that
   does `br x8` through table 0x537210 keyed on byte_56E454 (unexpected byte ->
   jump to garbage -> crash), followed by `tbz w0,#0, 0x219140`. Replace the call
   with `mov w0,#1`: skip the unsafe indirect-dispatch check and force the main
   event-loop path (bit0=1 -> tbz falls through to 0x2190A8). */
PATCH_LIB("libanogs.so", "0x28CF04", "1F 20 03 D5");
PATCH_LIB("libanogs.so", "0x2190A0", "20 00 80 52");
/* Online 10-year ban (working-bypass reference): Case-37 get3 report.
   cmd 37 -> sub_1C94B8 -> bl sub_22F374 (builds/decrypts the get3 payload
   "get3_%d, %p"). Return immediately so the report is never produced. */
PATCH_LIB("libanogs.so", "0x22F374", "C0 03 5F D6");
/* Case 37 (game-side termination-message query, SecurityTypes.cpp:156;
   the dispatcher stores sub_22F374's return into the caller's out pointer).
   With sub_22F374 neutralised that value is the sub_22EE80 singleton
   pointer, i.e. garbage read as a string. Write NULL to the out pointer
   and take the dispatcher's own return-0 path (0x1C9CA0: w24=0 -> w0=0),
   so both the game and the internal verdict emission get "no message". */
PATCH_LIB("libanogs.so", "0x1C94B8", "BF 02 00 F9 1F 20 03 D5 F8 01 00 14");
/* Case 42: sets the global byte at 0x56DABC (=1) after two event helpers
   and a log call, nothing else. The case's normal result is already 0, so
   branch straight to the return-0 path and skip the flag + events. */
PATCH_LIB("libanogs.so", "0x1C9494", "03 02 00 14");
/* Online 10-year ban: sub_2F43B0 is the zlib inflate_table used by the
   SDK's config codec. Returning early breaks decompression of the server
   config, so the config-driven checks (tag-3 hash report and friends)
   never get their records and never run. */
PATCH_LIB("libanogs.so", "0x2F43B0", "C0 03 5F D6");
/* Kill-hook trap in the fatal path sub_2AB40C: after the self-kill it calls
   0x4C5820(2) and then fills 1024 bytes at x29-16 with a byte-index pattern.
   That range covers the region's own saved registers (x29/x30 @sp+80,
   x21 @sp+96, x20/x19 @sp+112), so its epilogue restores garbage and the
   thread crashes — i.e. if the kill is neutralised, the fallback still
   terminates us. Skip the fill and take the normal exit at 0x2AB494
   (w0=2, 0x4C5820(2), clean epilogue). */
 PATCH_LIB("libanogs.so", "0x2AB448", "13 00 00 14");
/* --- kill-67 / term-ban port (kills.txt, anogs A-side only) ----------------
   ports the "KILL 67 ALL + BULLET UPLOADE" and antiban sections. Every site
   below was byte-verified against this libanogs build and every branch target
   stays inside the same decompiled function. Not ported:
   - all "RET" entries: the file encodes `00 00 5F D6` = `ret x0` (not `ret`)
     and those sites are mid-function, so the original intent is unrecoverable;
   - 0x375F24/0x475318/0x1C552C/0x3FF570 (invalid 8-byte A64 words) and
     0x3ADDF0/0x419D64/0x3FD4A0 (0xEC000000, `orn x0,x0,x1`);
   - the E-side (libUE4) entries: 0x728A674 maps to our 0x7276674 inside an
     epilogue under the -0x14000 shift, so they are build-specific. */
 PATCH_LIB("libanogs.so", "0x218FEC", "1F 20 03 D5");           /* kill 67: skip one-time init sub_218EE8 */
 PATCH_LIB("libanogs.so", "0x2B4878", "00 00 80 52 C0 03 5F D6"); /* bps "Aim bp": maps/string classifier -> 0 */
 PATCH_LIB("libanogs.so", "0x4C5B64", "08 00 00 14");            /* mmap antiban: skip page-size init, all sizes go plain mmap */
 PATCH_LIB("libanogs.so", "0x38B1B0", "1F 20 03 D5");            /* Vulkan dlsym detection -> false */
 PATCH_LIB("libanogs.so", "0x37CA18", "1F 20 03 D5");            /* /proc/self/maps injection scan -> skip found-path */
 PATCH_LIB("libanogs.so", "0x40DF84", "35 00 00 14");            /* hash scan: skip indirect call block */
 PATCH_LIB("libanogs.so", "0x40E060", "1F 00 00 14");            /* hash scan: skip second call block */

/* --- libanort.so (ACE runtime) --------------------------------------------
   The reference cheat's two `b .` freezes (0x13CC3C CRC32, 0x1426F0 memcmp)
   are the source of the remaining ~10-minute online term: both primitives sit
   on the live ACE path, not only on integrity checks. CRC32 (sub_13CC3C) is
   the upload checksum (sub_16D5FC, 4096-byte chunks) and the receive
   dispatcher verifier (sub_16D980); memcmp (sub_1426F0) verifies downloaded
   config signatures (sub_C51D0 reads a 32-byte digest, sub_150438 128 bytes).
   A frozen primitive hangs the ACE thread -> heartbeats stop -> the server
   terminates the session after its timeout. Restore both and neutralise the
   checks our own patches would otherwise trip:

   - 0x935F4(a1, idx): module section CRC check, called only from the timer
     driver sub_928D4. Table aUINFLQX (file off 0x1CA168, 80-byte entries):
     idx0 = whole .text (0x2b9a0/0x15802c), idx1 = .data, idx2 = .rodata,
     idx3/4 = header regions; +32 holds the expected MD5 hex string. Our NOPs
     and hook trampolines change .text -> idx0 mismatch -> event 50 report.
     Return 0 = pass. The companion dword_1D28A4 table inside sub_928D4
     (10 fixed ranges incl. the CRC32 function itself 0x13CC3C/0x40) covers
     none of our patched offsets, so it passes once CRC32 is real again.
   - 0xA2FE8(a1): recomputes MD5(.text+.rodata) and returns CRC32 of the hex
     digest, storing it at a1+52. sub_A27B0 (server "verify module hash"
     handler) compares it with the expected value from sub_A3488 (CRC32 of
     the stored expected digest) and reports event 56 "c:%x;e:%x" on
     mismatch. Return the expected value instead (pass-through hook on
     0xA3488 only to obtain its address) -> comparison always clean and the
     a1+52 cache stays consistent.
   - 0x43D1C: hash-DB lookup of the read-hook wrapper sub_40FA0 (g_aco_array
     read callback). For a buffer starting "MZ" (Windows PE = PC/emulator
     artifact) with size >= 0x1000 and a matching path pattern it can
     exit_group(). 0 = "not in DB" -> the wrapper returns the original read.
     Its cache validator sub_4296C becomes unreachable too.
   - 0x13E428: report data collector. Type 6 = the MZ/PE evidence chunk
     attached by sub_40FA0; drop only type 6, pass every other type through.

   - 0xA57E0/0xA5E28: aUINFLTF (file 0x1CA31C, marker #U#I#N#F#L#T#F#,
     entries {0,2,3,4}) is the libanogs module table: entry 0 = libanogs
     .text (0x1C4910/0x358C28) + expected MD5 "1b6b344c...". sub_A57E0
     recomputes MD5(.text)+CRC32 per entry, sub_A5E28 returns the expected
     CRC32 of the stored ASCII digests. Handler sub_A4FDC compares them and
     reports events 28/74 "c:%x;e:%x" on mismatch. Because the cheat patches
     libanogs .text, the computed hash never matches; with the reference
     freeze on CRC32 this handler hangs instead (heartbeat timeout = the
     ~10-minute term). Return the expected value for the computed side.
   - 0xA0078: libanort .text MD5 check (0x2b9a0/0x15802c vs "997f1e16..." at
     byte_1D2188), reports events 50/51 "r:%s,c:%s" on mismatch. Return 0.

   The two NOPs stay as in the reference dump: 0x46C78 = bl sub_FDC64 in the
   sub_467AC anti-tamper state machine, 0x13C650 = blr x8 (virtual call) in
   sub_13C638. Neither offset is covered by dword_1D28A4. */
PATCH_LIB("libanort.so", "0x46C78", "1F 20 03 D5");
PATCH_LIB("libanort.so", "0x13C650", "1F 20 03 D5");

__int64 (*o_sub_935F4)(__int64 a1, int a2) = 0;
__int64 h_sub_935F4(__int64 a1, int a2) { return 0LL; }
HOOK_LIB("libanort.so", "0x935F4", h_sub_935F4, o_sub_935F4);

__int64 (*o_sub_A3488)(void) = 0;
__int64 h_sub_A3488(void) { return o_sub_A3488(); }
HOOK_LIB("libanort.so", "0xA3488", h_sub_A3488, o_sub_A3488);

__int64 (*o_sub_A2FE8)(__int64 a1) = 0;
__int64 h_sub_A2FE8(__int64 a1)
{
    __int64 r;
    if ( !o_sub_A3488 )
        return o_sub_A2FE8(a1);
    r = o_sub_A3488();
    *(int *)(a1 + 52) = (int)r;
    return r;
}
HOOK_LIB("libanort.so", "0xA2FE8", h_sub_A2FE8, o_sub_A2FE8);

__int64 (*o_sub_43D1C)(__int64 a1, unsigned int a2, int a3, __int64 a4) = 0;
__int64 h_sub_43D1C(__int64 a1, unsigned int a2, int a3, __int64 a4) { return 0LL; }
HOOK_LIB("libanort.so", "0x43D1C", h_sub_43D1C, o_sub_43D1C);

void (*o_sub_13E428)(unsigned int *a1, unsigned int a2, char a3, char a4, unsigned int *a5) = 0;
void h_sub_13E428(unsigned int *a1, unsigned int a2, char a3, char a4, unsigned int *a5)
{
    if ( a4 == 6 )
        return;
    o_sub_13E428(a1, a2, a3, a4, a5);
}
HOOK_LIB("libanort.so", "0x13E428", h_sub_13E428, o_sub_13E428);

__int64 (*o_sub_A5E28)(void) = 0;
__int64 h_sub_A5E28(void) { return o_sub_A5E28(); }
HOOK_LIB("libanort.so", "0xA5E28", h_sub_A5E28, o_sub_A5E28);

__int64 (*o_sub_A57E0)(__int64 a1) = 0;
__int64 h_sub_A57E0(__int64 a1)
{
    if ( o_sub_A5E28 )
        return o_sub_A5E28();
    return o_sub_A57E0(a1);
}
HOOK_LIB("libanort.so", "0xA57E0", h_sub_A57E0, o_sub_A57E0);

__int64 (*o_sub_A0078)(__int64 *a1) = 0;
__int64 h_sub_A0078(__int64 *a1) { return 0LL; }
HOOK_LIB("libanort.so", "0xA0078", h_sub_A0078, o_sub_A0078);

/* --- libUE4.so (game module) ----------------------------------------------
   AndroidSo = GetAndroidSOVersion thunk at 0x80DCDB8.  The AndroidThunk
   name registry lives in .data.rel.ro around 0xe439c00 (0x18-byte entries
   {name, code, 0}, sorted by name, filled by R_AARCH64_RELATIVE).  Entry
   0xe439d00 is plain: "GetAndroidSOVersion" @0x444d9ea -> 0x80DCDB8.
   The neighbouring 0xe439d18 entry (0x80DCDEC) is a different, name-erased
   "GetAndroidSo..." string getter (FString builder at 0x7F7DAEC), not this
   thunk.  Body: refcount guard [x1+0x20] (ldr/cmp/cinc/str) ->
   bl 0x7F67984 -> str w0,[x19] -> ret; x2 is the out-param.  The
   implementation 0x7F67984 is XOR-0x83 encoded on disk (decoded at runtime
   by ACE); alt registrations 0x80FF3A0 (open) and 0x7EC7D08 (VM).
   Reference patch (w.txt 0x80DCDB8): return 66 and also write 66 into the
   out-param so the caller never reads uninitialised memory.  (The
   "mov x0,#0; ret" variant leaves *x2 untouched -> garbage in the caller.) */
PATCH_LIB("libUE4.so", "0x80DCDB8", "41 08 80 D2 41 00 00 B9 40 08 80 D2 C0 03 5F D6");

/* AndroidSo status ("AndSo" reference hook). 0x7E67494 sits in the
   ACE-encrypted libUE4 region (file bytes are junk, decrypted at runtime),
   so it has no static BL callers; the reference clears the 0x40 detection
   flag the function writes to the out-param. The alternative blind patch is
   the same "OK" magic as above: 40 08 80 D2 C0 03 5F D6 (return 66). */
__int64 (*o_sub_7E67494)(__int64 a1, __int64 a2, int *a3) = 0;
__int64 h_sub_7E67494(__int64 a1, __int64 a2, int *a3)
{
    __int64 r = o_sub_7E67494(a1, a2, a3);
    if ( a3 && *a3 == 64 )
        *a3 = 0;
    return r;
}
HOOK_LIB("libUE4.so", "0x7E67494", h_sub_7E67494, o_sub_7E67494);
