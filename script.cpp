/*
===============================================================================
 README - MaskedCustom (True Disguise / Anonymous Outlaw) - v1.4.3
===============================================================================
 v1.4.3 - second runtime log (8 min session, 5 episodes):
 - VERIFIED: every suppression engage was matched by a release (held 30 s,
   1.5 s, 30 s, 50 s; ignore=0 + lawSense=0 each time). The v1.4.1 one-way trap
   is fixed. avg update 58 us, no post-warmup spike.
 - The suppression-stuck anomaly fired EVERY FRAME (582 identical lines). It is
   now once per disguise.
 - STATE treated line-of-sight flicker as a transition (~100 duplicate lines);
   'seen' no longer triggers a line but is still printed when something changes.
 - LAW_PASS logs only when its counters change.
 - Performance max excludes the first 120 frames (boot hitch pinned maxUpdateUs
   at 17 ms and made the number meaningless).
 - Wanted-globals: an empty label buffer is legitimate (no suspect described
   yet). Rejecting zeros disabled the override in every episode. Auto mode now
   accepts empty labels and still rejects non-printable garbage.
 - New GLOBALS_PROBE logs the stride between adjacent global indices and the
   u64/lo32/hi32 of each of the four indices, at incident_start / wanted_up /
   reveal / first_apply, so the field widths can be settled from data instead of
   assumption. Auto mode keeps the write path OFF until that is confirmed.
===============================================================================
 v1.4.2 - diagnostics subsystem:
 - The log is ALWAYS on (no flag needed) and every line is self-describing:
   [wall clock][session uptime][frame][level][tag] message.
 - STATE lines are written only when the decision state changes. The old
   per-frame TICK wall is gone; HB heartbeats every 15-60 s prove liveness.
 - REPORT blocks carry config, episode state, appearance/pose, suppression,
   wanted/bounty, performance counters, the wanted-globals verdict and the last
   64 events. They are emitted automatically on the first occurrence of each
   anomaly, on disguise expiry, at the end of any episode that used a disguise,
   on the diagnostics hotkey and at unload.
 - The mod now diagnoses itself instead of silently misbehaving:
   suppressed-but-wanted-stuck, wanted pinned for 90 s, everyone-ignore leaking
   past an episode, bounty-clamp thrash, update() over 8 ms, unknown clothing
   signature, rejected globals layout.
 - Previous session is preserved as MaskedCustom.prev.log for run comparison.
===============================================================================
 v1.4.1 (runtime-log driven):
 - Disguise suppression is hard-bounded by DisguiseMaxDurationMs. A session log
   showed the mod holding SET_EVERYONE_IGNORE_PLAYER for 148 s with the wanted
   level pinned at 1 and 114 s of clear law line-of-sight: the 1.4.0 attempt
   cap silently removed the only thing that ever cleared the pursuit.
 - Escape retries are no longer capped by a fixed attempt count; the duration
   bound replaces it, so suppression always ends.
 - TASK::CLEAR_PED_TASKS is applied at most once per cop per disguise. Clearing
   the same ten cops every 500 ms reset their AI forever, which kept the law
   incident open.
 - WANTED_GLOBALS_REJECTED now logs a one-shot hex/ASCII dump of the raw
   globals so the offsets and field widths can be corrected from evidence.
===============================================================================
 A Red Dead Redemption 2 ScriptHook C++ mod that makes masks, bandanas,
 clothing swaps, and mount/horse context behave like real disguises.

 Features:
 - Mask & Bandana Anonymity: Keeps your identity hidden while masked in sight
   of lawmen or active searchers; blows cover if you unmask in their sight.
 - Bounty Protection: Rolls back new bounties to your baseline/saved bounty
   while your identity remains hidden. A reduced bounty (paid/pardoned) is
   adopted only after it persists, so a one-frame read of 0 cannot erase it.
 - Unknown Suspect UI: Overrides wanted identity/suspect globals on build
   1491.50 with LAW_UI_UNKNOWN_SUSPECT when enabled. The override refuses to
   touch memory whose layout does not match its documented assumptions; see
   "WantedGlobals" below and the WantedGlobalsLayout setting.
 - Outfit & Mount Evasion: Changing your visible clothing AND/OR swapping your
   mount while out of sight establishes a single, persistent fresh disguise
   that holds when returning to range - until you wear the reported outfit
   again, get back on a reported mount (when TrackMountDisguise is enabled),
   or unmask in sight.
 - Reveal & Re-disguise: If your identity is already revealed, changing your
   outfit again *out of sight* (to something that is not the reported outfit)
   drops you back to anonymous for this episode. Simply being seen in the
   reported outfit, or unmasking in sight, keeps you revealed.
 - Mission & Flicker Safety: Yields during missions, death, or clean wanted
   states, with rollover-safe timing and a short grace period against native
   state flicker.

 Configuration (MaskedCustom.ini):
 Backward-compatible with existing keys; appends new ones without overwriting
 existing user values:
 - DisableDuringMissions=1   (Disables mod logic while a mission is active)
 - HideIdentityWhileMasked=1  (Overrides wanted HUD identity globals while hidden)
 - EvadeByChangingClothes=1   (Enables breaking pursuit by changing clothes/mount)
 - TrackMountDisguise=1      (Includes active mount/horse in disguise matching)
 - DetectionRadius=65        (Clamped 15..150 meters for law/searcher checks)
 - IncidentGraceMs=500       (Clamped 0..3000 ms against brief state flicker)
 - BreakActivePursuit=1      (If 1, clears combat tasks on engaged cops when a
    disguise is active; limited to DetectionRadius around the player)
 - BountyRollback=1          (If 0, bounties accrue normally even while disguised)
 - CombatRevealsIdentity=1   (If 0, a combat opponent who is NOT a lawman and
    NOT flagged as investigating no longer counts as "seen" - so a fight with
    wildlife or an unrelated hostile won't block or break an active disguise.
    REL_COP and active investigation always count regardless of this setting.)
 - DisguiseEscapeDelayMs=20000 (Clamped 0..120000. While a fresh disguise is
    worn and the wanted level refuses to clear, force-lose the pursuit after
    this long. 0 disables the forced escape.)
 - DisguiseEscapeGraceMs=10000 (NEW. Clamped 0..60000. How long the disguise
    keeps holding after a forced escape, bridging the wanted-state teardown.)
 - DisguiseMaxDurationMs=120000 (NEW. Clamped 0..600000, 0 = unlimited. Hard
    bound on how long suppression may run for one disguise. While suppression
    is active the game can keep an incident "found" forever, so when this
    expires the mod releases SET_EVERYONE_IGNORE_PLAYER / law-sense and does
    not re-arm the disguise until the wanted episode is fully over. Without
    this the player can get pinned at wanted=1 with the whole world ignoring
    them and no way out.)
 - WantedGlobalsLayout=auto   (NEW. "auto" refuses to write identity globals
    whose ranges overlap or whose contents do not look like wanted labels.
    "legacy" restores the exact pre-1.4.0 write pattern - only use it if you
    have verified the offsets against a globals dump for your build.)
 - DiagnosticsHotkeyVk=121   (NEW. Virtual-key code that writes a diagnostic
    REPORT on demand, default F10. 0 disables the hotkey. The log itself is
    always written to %LOCALAPPDATA%\MaskedCustom.log.)
 - DebugOverlay=0            (Toggles the on-screen debug text; the log file
    is written regardless of this setting.)

 Known limitations:
 - The wanted-identity global indices below target RDR2 build 1.0.1491.50 and
   are carried over unchanged from the original version of this file. They
   are NOT independently re-verified here - confirm them against your own
   current globals dump before relying on identity hiding.
   A v1.4.3 runtime probe (64 raw bytes at the suspect index) showed the suspect
   slot holding 0x0000024BFFFFFFFF - i.e. 32-bit -1 followed by 32-bit 587 -
   which does not match the assumed 64-bit handle, while identity and both label
   buffers read as empty. Auto mode therefore refuses to write and logs the
   reason; WantedGlobalsLayout=legacy reproduces the original 64-bit write
   pattern. The GLOBALS_PROBE lines in the log (stride + per-index u64/lo32/hi32)
   are the evidence needed to settle the field widths.
 - Native signatures were checked against the generated sdk/natives.h in this
   repository. Behavioural assumptions that cannot be checked from a header
   (trace type 17, "mask_up" wearable state, REL_COP group hash, whether
   SET_LAW_SENSE_RANGE_MODIFIER is sticky) are flagged in comments where used.
===============================================================================
*/

#include "script.h"
#include <Windows.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdarg>
#include <cstdint>

// ---------------------------------------------------------------------------
// Tunables that are part of the runtime contract (not user config).
// ---------------------------------------------------------------------------
static constexpr int   kPedScanCapacity       = 384;   // ScriptHook ped pool cap
static constexpr int   kThreatCapacity        = 64;    // cached law/search peds
static constexpr int   kMaxPedComponents      = 32;    // RDR2 ped component cap
static constexpr DWORD kAppearanceSampleMs    = 50;    // mask/clothing resample
static constexpr int   kAppearanceConfirmHits = 2;     // debounce for new outfit
static constexpr DWORD kThreatRescanMs        = 250;   // world -> threat list
static constexpr DWORD kLosCacheMs            = 50;    // perception cache
static constexpr DWORD kLawPassIntervalMs     = 250;   // speech/task pass
static constexpr DWORD kPursuitBreakMs        = 500;   // task-clear cadence
static constexpr DWORD kLawModifierReapplyMs  = 500;   // re-assert law sense
static constexpr DWORD kLayoutRescanMs        = 5000;  // component layout TTL
static constexpr DWORD kPaidBountyConfirmMs   = 1500;  // bounty-drop debounce
static constexpr float kTeleportSq            = 16.0f; // 4 m = new scene
static constexpr UINT64 kPerfWarmupFrames     = 120;

// ---------------------------------------------------------------------------
// Configuration
// ---------------------------------------------------------------------------
struct ModConfig
{
    bool  disableDuringMissions = true;
    bool  hideIdentity = true;
    bool  evadeByChangingClothes = true;
    bool  trackMountDisguise = true;
    float detectionRadius = 65.0f;
    int   incidentGraceMs = 500;
    bool  combatRevealsIdentity = true;
    bool  breakActivePursuit = true;
    bool  bountyRollback = true;
    int   disguiseEscapeDelayMs = 20000;
    int   disguiseEscapeGraceMs = 10000;   // NEW in 1.4.0
    int   disguiseMaxDurationMs = 120000;  // NEW in 1.4.1 - hard bound on suppression
    bool  debugOverlay = false;
    bool  legacyWantedGlobals = false;     // NEW in 1.4.0 (WantedGlobalsLayout)
    unsigned int diagnosticsHotkeyVk = 121; // NEW in 1.4.2: F10 dumps a report
};

static HMODULE   g_module = nullptr;
static char      g_iniPath[MAX_PATH] = {};
static bool      g_configLoaded = false;
static ModConfig g_cfg;

// ---------------------------------------------------------------------------
// Rollover-safe time helpers.
//
// MISC::GET_GAME_TIMER() returns an int and can be negative; every timestamp
// here is stored as DWORD and only ever compared with a *signed difference*.
// Never use "now < deadline" - that breaks when the 32-bit counter wraps.
// ---------------------------------------------------------------------------
static bool elapsedAtLeast(DWORD now, DWORD since, DWORD intervalMs)
{
    return static_cast<int32_t>(now - since) >= static_cast<int32_t>(intervalMs);
}

static int clampInt(int value, int lo, int hi)
{
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

struct Timer
{
    DWORD start = 0;
    bool  valid = false;

    void reset() { start = 0; valid = false; }
    void restart(DWORD now) { start = now; valid = true; }

    bool beginIfIdle(DWORD now)
    {
        if (valid) return false;
        restart(now);
        return true;
    }

    DWORD elapsed(DWORD now) const { return valid ? (now - start) : 0u; }

    // Elapsed at least intervalMs (does not re-arm).
    bool reached(DWORD now, DWORD intervalMs) const
    {
        return valid && elapsedAtLeast(now, start, intervalMs);
    }

    // Periodic: true at most once per periodMs, auto re-arms.
    bool due(DWORD now, DWORD periodMs)
    {
        if (!valid)
        {
            restart(now);
            return true;
        }
        if (!elapsedAtLeast(now, start, periodMs))
            return false;
        start = now;
        return true;
    }
};

// ---------------------------------------------------------------------------
// Diagnostics / logging subsystem
//
// Design goals (why this exists):
//  - ALWAYS ON. A bug report should never require re-running with a flag, so
//    evidence exists for every session by default.
//  - Self-describing lines: wall clock, session uptime, frame, level, tag.
//  - Change-only state logging plus a slow heartbeat instead of one line per
//    frame. The old log was ~90% identical lines, which hid the signal.
//  - A ring buffer of the last 64 events is replayed inside every REPORT, so
//    the context that led to a problem survives even when the log is truncated.
//  - REPORT blocks are emitted automatically on the first occurrence of each
//    anomaly, when an episode ends, on the diagnostics hotkey, and at unload.
//  - Anomalies are self-diagnosing: the mod says "suppression has been held for
//    148s at wanted=1" instead of silently doing it.
// ---------------------------------------------------------------------------
static constexpr const char* kModVersion = "1.4.3";

enum LogLevel { kLogInfo = 0, kLogWarn = 1, kLogError = 2 };

enum AnomalyId
{
    kAnomGlobalsRejected = 0,
    kAnomClothingUnknown,
    kAnomSuppressionStuck,
    kAnomIgnoreLeak,
    kAnomWantedPinned,
    kAnomBountyThrash,
    kAnomFrameSpike,
    kAnomNoThreatsWhileSeen,
    kAnomCount
};

static FILE*         s_logFile = nullptr;
static char          s_logPath[MAX_PATH] = {};
static bool          s_logInitialized = false;
static volatile LONG s_logShutdown = 0;
static volatile LONG s_reportRequest = 0;

static DWORD  s_logGameMs = 0;
static UINT64 s_logFrame = 0;
static DWORD  s_logSessionStart = 0;
static UINT64 s_logLines = 0;

static constexpr int kRingCapacity = 64;
static constexpr int kRingTextMax = 120;

struct RingEntry
{
    DWORD  gameMs = 0;
    UINT64 frame = 0;
    char   level = 'I';
    char   tag[12] = {};
    char   text[kRingTextMax] = {};
};

static RingEntry s_ring[kRingCapacity];
static int s_ringHead = 0;
static int s_ringCount = 0;

struct DiagnosticsCounters
{
    UINT64 frames = 0;
    UINT64 slowFrames = 0;
    double msSum = 0.0;
    double msMax = 0.0;
    UINT64 threatScans = 0;
    UINT64 losChecks = 0;
    UINT64 appearanceSamples = 0;
    UINT64 lawPasses = 0;
    UINT64 episodes = 0;
    UINT64 reveals = 0;
    UINT64 escapeTimeouts = 0;
    UINT64 bountyClamps = 0;
    UINT64 anomalies = 0;
    UINT64 reports = 0;
};

static DiagnosticsCounters s_diag;
static bool s_anomalySeen[kAnomCount] = {};

// The shutdown report is written from DllMain while the script thread may still
// be logging, so file access is serialised. Uncontended cost is negligible.
static SRWLOCK s_logLock = SRWLOCK_INIT;

static void dumpReport(const char* reason);

static void pushRing(int level, const char* tag, const char* text)
{
    // Report/ring lines are meta output; keep them out of the history so the
    // next REPORT shows the actual event stream.
    if (strcmp(tag, "REPORT") == 0 || strcmp(tag, "RING") == 0)
        return;

    RingEntry& e = s_ring[s_ringHead];
    e.gameMs = s_logGameMs;
    e.frame = s_logFrame;
    e.level = (level == kLogError) ? 'E' : (level == kLogWarn) ? 'W' : 'I';
    strncpy_s(e.tag, sizeof(e.tag), tag, _TRUNCATE);
    strncpy_s(e.text, sizeof(e.text), text, _TRUNCATE);

    s_ringHead = (s_ringHead + 1) % kRingCapacity;
    if (s_ringCount < kRingCapacity)
        ++s_ringCount;
}

static void logWriteText(int level, const char* tag, const char* text)
{
    if (InterlockedCompareExchange(&s_logShutdown, 0, 0) != 0)
        return;

    // The ring is filled even when the file could not be opened, so a later
    // REPORT still carries the recent history.
    pushRing(level, tag, text);

    SYSTEMTIME st = {};
    GetLocalTime(&st);
    const DWORD uptimeMs = s_logSessionStart ? (GetTickCount() - s_logSessionStart) : 0;

    AcquireSRWLockExclusive(&s_logLock);
    if (s_logFile != nullptr)
    {
        fprintf(s_logFile,
            "[%02u:%02u:%02u.%03u][+%lu.%03lu][f%06llu][%c][%-9s] %s\n",
            st.wHour, st.wMinute, st.wSecond, st.wMilliseconds,
            static_cast<unsigned long>(uptimeMs / 1000),
            static_cast<unsigned long>(uptimeMs % 1000),
            static_cast<unsigned long long>(s_logFrame),
            (level == kLogError) ? 'E' : (level == kLogWarn) ? 'W' : 'I',
            tag,
            text);

        ++s_logLines;
        fflush(s_logFile);
    }
    ReleaseSRWLockExclusive(&s_logLock);
}

static void logWriteV(int level, const char* tag, const char* format, va_list args)
{
    char text[400] = {};
    vsnprintf(text, sizeof(text), format, args);
    logWriteText(level, tag, text);
}

static void logI(const char* tag, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    logWriteV(kLogInfo, tag, format, args);
    va_end(args);
}

static void logW(const char* tag, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    logWriteV(kLogWarn, tag, format, args);
    va_end(args);
}

static void logE(const char* tag, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    logWriteV(kLogError, tag, format, args);
    va_end(args);
}

// Legacy entry point: everything that used logLine keeps working, tagged EVENT.
static void logLine(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    logWriteV(kLogInfo, "EVENT", format, args);
    va_end(args);
}

// An anomaly is logged at error level and, on its FIRST occurrence, triggers a
// full report so the surrounding context is captured automatically.
static void logAnomaly(AnomalyId id, const char* format, ...)
{
    char text[360] = {};
    va_list args;
    va_start(args, format);
    vsnprintf(text, sizeof(text), format, args);
    va_end(args);

    ++s_diag.anomalies;

    const bool first = (id >= 0 && id < kAnomCount) ? !s_anomalySeen[id] : false;
    if (id >= 0 && id < kAnomCount)
        s_anomalySeen[id] = true;

    logWriteText(kLogError, "ANOMALY", text);

    if (first)
        dumpReport("anomaly");
}

static void closeLog()
{
    AcquireSRWLockExclusive(&s_logLock);
    InterlockedExchange(&s_logShutdown, 1);
    if (s_logFile != nullptr)
    {
        fflush(s_logFile);
        fclose(s_logFile);
        s_logFile = nullptr;
    }
    ReleaseSRWLockExclusive(&s_logLock);
    s_logInitialized = false;
}

static void initLog()
{
    if (s_logInitialized)
        return;
    s_logInitialized = true;

    s_logSessionStart = GetTickCount();

    char base[MAX_PATH] = {};
    const DWORD len = GetEnvironmentVariableA("LOCALAPPDATA", base, MAX_PATH);
    if (len == 0 || len >= MAX_PATH)
        return;

    // Never let the concatenation overflow s_logPath: MAX_PATH buffer, base may
    // already be up to MAX_PATH-1 characters.
    if (len + sizeof("\\MaskedCustom.log") >= MAX_PATH)
        return;

    sprintf_s(s_logPath, MAX_PATH, "%s\\MaskedCustom.log", base);

    // Keep the previous session for comparison: rotating is cheap and a run
    // comparison is often what identifies a regression.
    char prevPath[MAX_PATH] = {};
    if (len + sizeof("\\MaskedCustom.prev.log") < MAX_PATH)
    {
        sprintf_s(prevPath, MAX_PATH, "%s\\MaskedCustom.prev.log", base);
        MoveFileExA(s_logPath, prevPath, MOVEFILE_REPLACE_EXISTING);
    }

    if (fopen_s(&s_logFile, s_logPath, "w") != 0 || s_logFile == nullptr)
    {
        s_logFile = nullptr;
        return;
    }

    logI("SESSION", "MaskedCustom %s starting pid=%lu gameVersion=%d",
        kModVersion,
        static_cast<unsigned long>(GetCurrentProcessId()),
        static_cast<int>(getGameVersion()));

    logI("CFG", "missions=%d hideIdentity=%d evade=%d trackMount=%d radius=%.1f graceMs=%d combatReveals=%d breakPursuit=%d rollback=%d",
        g_cfg.disableDuringMissions ? 1 : 0,
        g_cfg.hideIdentity ? 1 : 0,
        g_cfg.evadeByChangingClothes ? 1 : 0,
        g_cfg.trackMountDisguise ? 1 : 0,
        g_cfg.detectionRadius,
        g_cfg.incidentGraceMs,
        g_cfg.combatRevealsIdentity ? 1 : 0,
        g_cfg.breakActivePursuit ? 1 : 0,
        g_cfg.bountyRollback ? 1 : 0);

    logI("CFG", "escapeDelayMs=%d escapeGraceMs=%d maxDisguiseMs=%d layout=%s hotkeyVk=%d overlay=%d",
        g_cfg.disguiseEscapeDelayMs,
        g_cfg.disguiseEscapeGraceMs,
        g_cfg.disguiseMaxDurationMs,
        g_cfg.legacyWantedGlobals ? "legacy" : "auto",
        static_cast<int>(g_cfg.diagnosticsHotkeyVk),
        g_cfg.debugOverlay ? 1 : 0);
}

// ---------------------------------------------------------------------------
// INI config
// ---------------------------------------------------------------------------
static void buildIniPath()
{
    if (g_iniPath[0] != '\0') return;
    char modulePath[MAX_PATH] = {};
    const DWORD length = GetModuleFileNameA(g_module, modulePath, MAX_PATH);
    if (length == 0 || length >= MAX_PATH) return;
    char* lastSlash = strrchr(modulePath, '\\');
    if (!lastSlash) return;
    lastSlash[1] = '\0';
    strcpy_s(g_iniPath, modulePath);
    strcat_s(g_iniPath, "MaskedCustom.ini");
}

static void ensureIniKey(const char* section, const char* key, const char* defaultVal)
{
    char sentinel[64] = {};
    GetPrivateProfileStringA(section, key, "__MASKEDCUSTOM_MISSING_KEY__", sentinel, sizeof(sentinel), g_iniPath);
    if (strcmp(sentinel, "__MASKEDCUSTOM_MISSING_KEY__") == 0)
    {
        WritePrivateProfileStringA(section, key, defaultVal, g_iniPath);
    }
}

static int readIniInt(const char* key, int defaultVal, int lo, int hi)
{
    return clampInt(GetPrivateProfileIntA("Settings", key, defaultVal, g_iniPath), lo, hi);
}

static void loadConfig()
{
    buildIniPath();
    if (g_iniPath[0] != '\0')
    {
        ensureIniKey("Settings", "DisableDuringMissions", "1");
        ensureIniKey("Settings", "HideIdentityWhileMasked", "1");
        ensureIniKey("Settings", "EvadeByChangingClothes", "1");
        ensureIniKey("Settings", "TrackMountDisguise", "1");
        ensureIniKey("Settings", "DetectionRadius", "65");
        ensureIniKey("Settings", "IncidentGraceMs", "500");
        ensureIniKey("Settings", "CombatRevealsIdentity", "1");
        ensureIniKey("Settings", "BreakActivePursuit", "1");
        ensureIniKey("Settings", "BountyRollback", "1");
        ensureIniKey("Settings", "DisguiseEscapeDelayMs", "20000");
        ensureIniKey("Settings", "DisguiseEscapeGraceMs", "10000");
        ensureIniKey("Settings", "DisguiseMaxDurationMs", "120000");
        ensureIniKey("Settings", "WantedGlobalsLayout", "auto");
        ensureIniKey("Settings", "DiagnosticsHotkeyVk", "121");
        ensureIniKey("Settings", "DebugOverlay", "0");

        g_cfg.disableDuringMissions = GetPrivateProfileIntA("Settings", "DisableDuringMissions", 1, g_iniPath) != 0;
        g_cfg.hideIdentity = GetPrivateProfileIntA("Settings", "HideIdentityWhileMasked", 1, g_iniPath) != 0;
        g_cfg.evadeByChangingClothes = GetPrivateProfileIntA("Settings", "EvadeByChangingClothes", 1, g_iniPath) != 0;
        g_cfg.trackMountDisguise = GetPrivateProfileIntA("Settings", "TrackMountDisguise", 1, g_iniPath) != 0;

        g_cfg.detectionRadius = static_cast<float>(readIniInt("DetectionRadius", 65, 15, 150));
        g_cfg.incidentGraceMs = readIniInt("IncidentGraceMs", 500, 0, 3000);

        g_cfg.combatRevealsIdentity = GetPrivateProfileIntA("Settings", "CombatRevealsIdentity", 1, g_iniPath) != 0;
        g_cfg.breakActivePursuit = GetPrivateProfileIntA("Settings", "BreakActivePursuit", 1, g_iniPath) != 0;
        g_cfg.bountyRollback = GetPrivateProfileIntA("Settings", "BountyRollback", 1, g_iniPath) != 0;

        g_cfg.disguiseEscapeDelayMs = readIniInt("DisguiseEscapeDelayMs", 20000, 0, 120000);
        g_cfg.disguiseEscapeGraceMs = readIniInt("DisguiseEscapeGraceMs", 10000, 0, 60000);
        g_cfg.disguiseMaxDurationMs = readIniInt("DisguiseMaxDurationMs", 120000, 0, 600000);

        char layout[32] = {};
        GetPrivateProfileStringA("Settings", "WantedGlobalsLayout", "auto", layout, sizeof(layout), g_iniPath);
        g_cfg.legacyWantedGlobals = (_stricmp(layout, "legacy") == 0);
        g_cfg.diagnosticsHotkeyVk = static_cast<unsigned int>(readIniInt("DiagnosticsHotkeyVk", 121, 0, 255));

        g_cfg.debugOverlay = GetPrivateProfileIntA("Settings", "DebugOverlay", 0, g_iniPath) != 0;
    }
    g_configLoaded = true;
    initLog();
}

// ---------------------------------------------------------------------------
// Cached hashes. Function-local static = initialised on first use, which is
// always the script thread inside update(); no other thread touches natives.
// ---------------------------------------------------------------------------
struct GameHashes
{
    Hash masks;
    Hash neckwear;
    Hash neckerchiefs;
    Hash maskUp;
    Hash relCop;
    Hash outfit[10];
};

static GameHashes buildHashes()
{
    GameHashes h = {};
    h.masks = MISC::GET_HASH_KEY("masks");
    h.neckwear = MISC::GET_HASH_KEY("neckwear");
    h.neckerchiefs = MISC::GET_HASH_KEY("neckerchiefs");
    h.maskUp = MISC::GET_HASH_KEY("mask_up");
    h.relCop = MISC::GET_HASH_KEY("REL_COP");
    h.outfit[0] = MISC::GET_HASH_KEY("hats");
    h.outfit[1] = MISC::GET_HASH_KEY("shirts_full");
    h.outfit[2] = MISC::GET_HASH_KEY("vests");
    h.outfit[3] = MISC::GET_HASH_KEY("coats");
    h.outfit[4] = MISC::GET_HASH_KEY("coats_closed");
    h.outfit[5] = MISC::GET_HASH_KEY("ponchos");
    h.outfit[6] = MISC::GET_HASH_KEY("cloaks");
    h.outfit[7] = MISC::GET_HASH_KEY("pants");
    h.outfit[8] = MISC::GET_HASH_KEY("chaps");
    h.outfit[9] = MISC::GET_HASH_KEY("boots");
    return h;
}

static const GameHashes& hashes()
{
    static const GameHashes h = buildHashes();
    return h;
}

static bool isOutfitCategory(Hash cat)
{
    const GameHashes& h = hashes();
    for (Hash allowed : h.outfit)
    {
        if (cat == allowed) return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Memory range validation for raw global writes.
// ---------------------------------------------------------------------------
static bool rangeIsAccessible(const void* address, size_t size, bool forWrite)
{
    if (address == nullptr || size == 0)
        return false;

    const uintptr_t start = reinterpret_cast<uintptr_t>(address);
    const uintptr_t end = start + size;
    if (end < start)
        return false;

    MEMORY_BASIC_INFORMATION info = {};
    if (VirtualQuery(address, &info, sizeof(info)) != sizeof(info))
        return false;

    if (info.State != MEM_COMMIT)
        return false;
    if (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))
        return false;

    const DWORD protection = info.Protect & 0xFF;
    const bool readable =
        protection == PAGE_READONLY ||
        protection == PAGE_READWRITE ||
        protection == PAGE_WRITECOPY ||
        protection == PAGE_EXECUTE_READ ||
        protection == PAGE_EXECUTE_READWRITE ||
        protection == PAGE_EXECUTE_WRITECOPY;
    if (!readable)
        return false;

    if (forWrite)
    {
        const bool writable =
            protection == PAGE_READWRITE ||
            protection == PAGE_WRITECOPY ||
            protection == PAGE_EXECUTE_READWRITE ||
            protection == PAGE_EXECUTE_WRITECOPY;
        if (!writable)
            return false;
    }

    const uintptr_t regionStart = reinterpret_cast<uintptr_t>(info.BaseAddress);
    const uintptr_t regionEnd = regionStart + info.RegionSize;
    return regionStart <= start && regionEnd >= end;
}

// ---------------------------------------------------------------------------
// Wanted identity globals (RDR2 build 1491.50 - UNVERIFIED, see README).
//
// Hardening rules introduced in 1.4.0:
//  1. The four regions must not overlap inside themselves. The carried-over
//     offsets are 1-3 bytes apart while this code writes 8-byte scalars and
//     24-byte strings, so on any layout where they really are contiguous the
//     original code would scribble over its own fields *and* neighbouring
//     globals every frame. "auto" mode refuses that.
//  2. A label must be a non-empty printable NUL-terminated string (or our own
//     leftover sentinel). All-zero memory - the classic symptom of a wrong
//     global index - is rejected instead of being "validated" as a label.
//  3. Backup capture is per-field and refuses to snapshot our own sentinel,
//     so a failed restore can never turn the override into the new "saved"
//     baseline.
// ---------------------------------------------------------------------------
namespace WantedGlobals
{
    constexpr int    kSecondLabelOffset = 0x1d8448;
    constexpr int    kThirdLabelOffset = 0x1d844b;
    constexpr int    kIdentityOffset = 0x1d8447;
    constexpr int    kSuspectOffset = 0x1d8446;
    constexpr char   kUnknownSuspectText[] = "LAW_UI_UNKNOWN_SUSPECT";
    constexpr size_t kLabelBytes = 24;
    constexpr size_t kScalarBytes = sizeof(UINT64);

    struct Layout
    {
        char*   secondLabel = nullptr;
        char*   thirdLabel = nullptr;
        UINT64* identity = nullptr;
        UINT64* suspect = nullptr;
    };

    struct Snapshot
    {
        bool   captured = false;
        bool   secondValid = false;
        bool   thirdValid = false;
        bool   identityValid = false;
        bool   suspectValid = false;
        char   second[kLabelBytes] = {};
        char   third[kLabelBytes] = {};
        UINT64 identity = 0;
        UINT64 suspect = 0;
    };

    static Snapshot s_snapshot;
    static bool     s_rejectedLogged = false;
    static bool     s_restoreRetryLogged = false;
    static char     s_verdict[192] = "not evaluated";

    static void setVerdict(const char* text)
    {
        strncpy_s(s_verdict, text, _TRUNCATE);
    }

    // Read by dumpReport so the diagnostic bundle always states whether the
    // identity override is live and why not.
    static const char* verdictText()
    {
        return s_verdict;
    }

    static void writeFixed24(char* dst, const char* src)
    {
        if (!dst) return;
        ZeroMemory(dst, kLabelBytes);
        if (!src) return;
        const size_t len = strlen(src);
        memcpy(dst, src, len > kLabelBytes - 1 ? kLabelBytes - 1 : len);
    }

    static bool equalsFixed24(const char* dst, const char* src)
    {
        if (!dst || !src) return false;
        const size_t len = strlen(src);
        const size_t n = len > kLabelBytes - 1 ? kLabelBytes - 1 : len;
        return memcmp(dst, src, n) == 0 && dst[n] == '\0';
    }

    // A wanted label is a short printable, NUL-terminated ASCII string, or an
    // empty slot. Empty is legitimate: with no suspect described yet the game
    // leaves the buffer zeroed (observed in a session log), so treating zeros
    // as "wrong offset" disabled the override exactly when it was needed.
    static bool looksLikeWantedLabel(const char* value)
    {
        if (!value) return false;
        if (equalsFixed24(value, kUnknownSuspectText))
            return true;   // leftover from a previous session; still restorable

        for (int i = 0; i < static_cast<int>(kLabelBytes); ++i)
        {
            const unsigned char ch = static_cast<unsigned char>(value[i]);
            if (ch == 0)
                return true;   // terminated: empty or real text
            if (ch < 0x20 || ch > 0x7E)
                return false;
        }
        return false;          // 24 printable bytes with no terminator
    }

    static bool looksLikeIdentityState(UINT64 value)
    {
        return value <= 4;
    }

    static bool looksLikeSuspectValue(UINT64 value)
    {
        return value == static_cast<UINT64>(-1) || value <= 0x7FFFFFFFULL;
    }

    static bool regionsOverlap(uintptr_t aStart, uintptr_t aEnd, uintptr_t bStart, uintptr_t bEnd)
    {
        return aStart < bEnd && bStart < aEnd;
    }

    // Resolve + validate. Returns false and fills 'why' when it is unsafe to
    // touch these globals.
    static bool resolve(Layout& out, char* why, size_t whyLen, bool legacyMode)
    {
        why[0] = '\0';
        out.secondLabel = reinterpret_cast<char*>(getGlobalPtr(kSecondLabelOffset));
        out.thirdLabel = reinterpret_cast<char*>(getGlobalPtr(kThirdLabelOffset));
        out.identity = getGlobalPtr(kIdentityOffset);
        out.suspect = getGlobalPtr(kSuspectOffset);

        if (out.secondLabel == nullptr || out.thirdLabel == nullptr ||
            out.identity == nullptr || out.suspect == nullptr)
        {
            snprintf(why, whyLen, "getGlobalPtr returned null");
            return false;
        }

        if (!rangeIsAccessible(out.secondLabel, kLabelBytes, true) ||
            !rangeIsAccessible(out.thirdLabel, kLabelBytes, true) ||
            !rangeIsAccessible(out.identity, kScalarBytes, true) ||
            !rangeIsAccessible(out.suspect, kScalarBytes, true))
        {
            snprintf(why, whyLen, "global range not committed/writable");
            return false;
        }

        if (!legacyMode)
        {
            const uintptr_t s2 = reinterpret_cast<uintptr_t>(out.secondLabel);
            const uintptr_t s3 = reinterpret_cast<uintptr_t>(out.thirdLabel);
            const uintptr_t id = reinterpret_cast<uintptr_t>(out.identity);
            const uintptr_t su = reinterpret_cast<uintptr_t>(out.suspect);

            if (regionsOverlap(s2, s2 + kLabelBytes, s3, s3 + kLabelBytes) ||
                regionsOverlap(id, id + kScalarBytes, su, su + kScalarBytes) ||
                regionsOverlap(s2, s2 + kLabelBytes, id, id + kScalarBytes) ||
                regionsOverlap(s2, s2 + kLabelBytes, su, su + kScalarBytes) ||
                regionsOverlap(s3, s3 + kLabelBytes, id, id + kScalarBytes) ||
                regionsOverlap(s3, s3 + kLabelBytes, su, su + kScalarBytes))
            {
                snprintf(why, whyLen,
                    "overlapping ranges (second=%llX third=%llX identity=%llX suspect=%llX)",
                    static_cast<unsigned long long>(s2),
                    static_cast<unsigned long long>(s3),
                    static_cast<unsigned long long>(id),
                    static_cast<unsigned long long>(su));
                return false;
            }
        }

        if (!looksLikeWantedLabel(out.secondLabel) || !looksLikeWantedLabel(out.thirdLabel))
        {
            snprintf(why, whyLen, "label contents do not look like wanted labels");
            return false;
        }
        if (!looksLikeIdentityState(*out.identity))
        {
            snprintf(why, whyLen, "identity value out of range (%llu)",
                static_cast<unsigned long long>(*out.identity));
            return false;
        }
        if (!looksLikeSuspectValue(*out.suspect))
        {
            snprintf(why, whyLen, "suspect value out of range");
            return false;
        }
        return true;
    }

    // Per-index decode. This is the decisive measurement: the stride between
    // two adjacent global indices tells us whether getGlobalPtr() indexes 8-byte
    // slots or bytes, and the u64/lo32/hi32 split shows whether these fields are
    // 64-bit scalars or packed 32-bit values. Runs a bounded number of times so
    // one session captures several game states (no suspect / suspect / revealed).
    static int s_probeCount = 0;

    static void describeIndex(const char* name, int index)
    {
        UINT64* p = getGlobalPtr(index);
        if (p == nullptr || !rangeIsAccessible(p, sizeof(UINT64), false))
        {
            logLine("GLOBALS_INDEX name=%-8s idx=0x%X unavailable", name, index);
            return;
        }

        const UINT64 v = *p;
        const unsigned lo = static_cast<unsigned>(v & 0xFFFFFFFFu);
        const unsigned hi = static_cast<unsigned>(v >> 32);

        char text[9] = {};
        for (int i = 0; i < 8; ++i)
        {
            const unsigned char c = static_cast<unsigned char>((v >> (8 * i)) & 0xFF);
            text[i] = (c >= 0x20 && c <= 0x7E) ? static_cast<char>(c) : '.';
        }

        logLine("GLOBALS_INDEX name=%-8s idx=0x%X addr=0x%p u64=0x%016llX lo32=0x%08X/%d hi32=0x%08X/%d text=%s",
            name,
            index,
            static_cast<void*>(p),
            static_cast<unsigned long long>(v),
            lo,
            static_cast<int>(lo),
            hi,
            static_cast<int>(hi),
            text);
    }

    static void probeState(const char* reason)
    {
        if (s_probeCount >= 8)
            return;
        ++s_probeCount;

        UINT64* base = getGlobalPtr(kSuspectOffset);
        UINT64* next = getGlobalPtr(kIdentityOffset);
        const long long stride =
            (base != nullptr && next != nullptr)
            ? static_cast<long long>(reinterpret_cast<uintptr_t>(next) - reinterpret_cast<uintptr_t>(base))
            : -1;

        logLine("GLOBALS_PROBE_BEGIN reason=%s stride_suspect_to_identity=%lld (%s)",
            reason,
            stride,
            (stride == 8) ? "8-byte slots" : (stride == 1) ? "byte indexed" : "unexpected");

        describeIndex("suspect", kSuspectOffset);
        describeIndex("identity", kIdentityOffset);
        describeIndex("second", kSecondLabelOffset);
        describeIndex("third", kThirdLabelOffset);

        logLine("GLOBALS_PROBE_END reason=%s", reason);
    }

    static void probeOnce(const char* verdict, const char* why)
    {
        static bool s_probed = false;
        if (s_probed) return;
        s_probed = true;

        // Read-only diagnostic: shows what is actually stored at the carried
        // over offsets so the offsets and field widths can be corrected from
        // evidence instead of guesswork. Runs once per session, for a valid
        // layout as well as a rejected one.
        char* base = reinterpret_cast<char*>(getGlobalPtr(kSuspectOffset));
        if (base == nullptr || !rangeIsAccessible(base, 64, false))
        {
            logLine("WANTED_GLOBALS_PROBE unavailable verdict=%s why=%s", verdict, why);
            return;
        }

        char hex[64 * 3 + 1] = {};
        char ascii[65] = {};
        for (int i = 0; i < 64; ++i)
        {
            const unsigned char c = static_cast<unsigned char>(base[i]);
            sprintf_s(hex + (i * 3), 4, "%02X ", c);
            ascii[i] = (c >= 0x20 && c <= 0x7E) ? static_cast<char>(c) : '.';
        }
        logLine("WANTED_GLOBALS_PROBE verdict=%s why=%s base=0x%X (suspect=+0 identity=+1 second=+2 third=+5)",
            verdict, why, kSuspectOffset);
        logLine("WANTED_GLOBALS_PROBE hex=%s", hex);
        logLine("WANTED_GLOBALS_PROBE ascii=%s", ascii);
    }

    static char s_lastRejectReason[192] = {};

    static void logRejected(const char* why)
    {
        setVerdict(why);
        probeOnce("rejected", why);

        // Log on reason CHANGE, not once ever: the first attempt of an episode
        // has empty labels, and the more informative reason (wrong field width)
        // only appears once the game has a real suspect.
        if (strcmp(why, s_lastRejectReason) != 0)
        {
            strncpy_s(s_lastRejectReason, why, _TRUNCATE);
            logLine("WANTED_GLOBALS_REJECTED reason=%s offsets second=0x%X third=0x%X identity=0x%X suspect=0x%X",
                why, kSecondLabelOffset, kThirdLabelOffset, kIdentityOffset, kSuspectOffset);
        }

        if (s_rejectedLogged)
            return;
        s_rejectedLogged = true;
        logLine("WANTED_GLOBALS_REJECTED identity hiding stays OFF; verify the globals against your build, "
            "or set WantedGlobalsLayout=legacy to force the pre-1.4.0 behaviour.");
        logAnomaly(kAnomGlobalsRejected, "wanted-globals layout rejected: %s (identity hiding disabled this session)", why);
    }

    static void capture(const Layout& l)
    {
        // Per-field: never snapshot a value that is already our own override,
        // otherwise a restore that failed earlier becomes the new "original".
        s_snapshot.secondValid = !equalsFixed24(l.secondLabel, kUnknownSuspectText);
        s_snapshot.thirdValid = !equalsFixed24(l.thirdLabel, kUnknownSuspectText);
        s_snapshot.identityValid = (*l.identity) != 2;
        s_snapshot.suspectValid = (*l.suspect) != static_cast<UINT64>(-1);

        if (s_snapshot.secondValid) memcpy(s_snapshot.second, l.secondLabel, kLabelBytes);
        if (s_snapshot.thirdValid) memcpy(s_snapshot.third, l.thirdLabel, kLabelBytes);
        if (s_snapshot.identityValid) s_snapshot.identity = *l.identity;
        if (s_snapshot.suspectValid) s_snapshot.suspect = *l.suspect;

        if (!s_snapshot.secondValid || !s_snapshot.thirdValid ||
            !s_snapshot.identityValid || !s_snapshot.suspectValid)
        {
            logLine("WANTED_GLOBALS_PARTIAL_BACKUP second=%d third=%d identity=%d suspect=%d",
                s_snapshot.secondValid ? 1 : 0,
                s_snapshot.thirdValid ? 1 : 0,
                s_snapshot.identityValid ? 1 : 0,
                s_snapshot.suspectValid ? 1 : 0);
        }
        s_snapshot.captured = true;
    }

    static void apply()
    {
        Layout l;
        char why[192] = {};
        if (!resolve(l, why, sizeof(why), g_cfg.legacyWantedGlobals))
        {
            logRejected(why);
            return;
        }

        setVerdict("valid");
        probeOnce("valid", "");

        if (!s_snapshot.captured)
            capture(l);

        static bool s_appliedLogged = false;
        if (!s_appliedLogged)
        {
            s_appliedLogged = true;
            logLine("WANTED_GLOBALS_APPLIED identity=%llu suspect=0x%016llX label2Valid=%d label3Valid=%d",
                static_cast<unsigned long long>(*l.identity),
                static_cast<unsigned long long>(*l.suspect),
                s_snapshot.secondValid ? 1 : 0,
                s_snapshot.thirdValid ? 1 : 0);
            probeState("first_apply");
        }

        if (!equalsFixed24(l.secondLabel, kUnknownSuspectText))
            writeFixed24(l.secondLabel, kUnknownSuspectText);
        if (!equalsFixed24(l.thirdLabel, kUnknownSuspectText))
            writeFixed24(l.thirdLabel, kUnknownSuspectText);

        if (*l.identity != 2)
            *l.identity = 2;
        if (*l.suspect != static_cast<UINT64>(-1))
            *l.suspect = static_cast<UINT64>(-1);
    }

    static void restore()
    {
        if (!s_snapshot.captured)
            return;

        Layout l;
        char why[192] = {};
        if (!resolve(l, why, sizeof(why), g_cfg.legacyWantedGlobals))
        {
            // Keep the snapshot: the next frame may resolve again (e.g. the
            // game temporarily shows empty labels while tearing an incident
            // down) and we must not lose the only copy of the original text.
            if (!s_restoreRetryLogged)
            {
                s_restoreRetryLogged = true;
                logLine("WANTED_GLOBALS_RESTORE_DEFERRED reason=%s", why);
            }
            return;
        }

        if (s_snapshot.secondValid && equalsFixed24(l.secondLabel, kUnknownSuspectText))
        {
            memcpy(l.secondLabel, s_snapshot.second, kLabelBytes);
            l.secondLabel[kLabelBytes - 1] = '\0';
        }
        if (s_snapshot.thirdValid && equalsFixed24(l.thirdLabel, kUnknownSuspectText))
        {
            memcpy(l.thirdLabel, s_snapshot.third, kLabelBytes);
            l.thirdLabel[kLabelBytes - 1] = '\0';
        }
        if (s_snapshot.identityValid && *l.identity == 2)
            *l.identity = s_snapshot.identity;
        if (s_snapshot.suspectValid && *l.suspect == static_cast<UINT64>(-1))
            *l.suspect = s_snapshot.suspect;

        s_snapshot = Snapshot();
        s_restoreRetryLogged = false;
    }
}

// ---------------------------------------------------------------------------
// Component layout cache.
//
// The per-index *category* of a ped only changes when the model changes, but
// the original code re-queried it (two natives per empty slot) on every frame,
// for both the mask check and the clothing signature. Cache it instead.
// ---------------------------------------------------------------------------
struct PedLayout
{
    bool  valid = false;
    Ped   ped = 0;
    Hash  model = 0;
    DWORD scannedAt = 0;
    int   count = 0;
    int   outfit[kMaxPedComponents] = {};
    Hash  outfitCategory[kMaxPedComponents] = {};
    int   outfitCount = 0;
    int   maskSlots[kMaxPedComponents] = {};
    int   maskCount = 0;
    int   neckSlots[kMaxPedComponents] = {};
    int   neckCount = 0;
};

static PedLayout s_layout;
static bool      s_componentOverflowLogged = false;

static Hash resolveComponentCategory(Ped ped, int componentIndex)
{
    Hash category = PED::_GET_CATEGORY_OF_COMPONENT_AT_INDEX(ped, componentIndex, 0);
    if (category == 0)
        category = PED::_GET_PED_COMPONENT_CATEGORY_BY_INDEX(ped, componentIndex);
    return category;
}

static bool getShopItemComponent(Ped ped, int componentIndex, Hash& outComponent, Hash& outWearableState)
{
    BOOL status = FALSE;
    outWearableState = 0;
    outComponent = PED::_GET_SHOP_ITEM_COMPONENT_AT_INDEX(ped, componentIndex, FALSE, &status, &outWearableState);
    if (outComponent == 0)
    {
        status = FALSE;
        outWearableState = 0;
        outComponent = PED::_GET_SHOP_ITEM_COMPONENT_AT_INDEX(ped, componentIndex, TRUE, &status, &outWearableState);
    }
    return outComponent != 0;
}

static void rebuildLayout(Ped ped, Hash model, DWORD now)
{
    const GameHashes& h = hashes();

    s_layout = PedLayout();
    s_layout.valid = true;
    s_layout.ped = ped;
    s_layout.model = model;
    s_layout.scannedAt = now;

    int count = PED::_GET_NUM_COMPONENTS_IN_PED(ped);
    if (count < 0) count = 0;
    if (count > kMaxPedComponents)
    {
        if (!s_componentOverflowLogged)
        {
            s_componentOverflowLogged = true;
            logLine("PED_COMPONENT_OVERFLOW raw=%d clamped=%d", count, kMaxPedComponents);
        }
        count = kMaxPedComponents;
    }
    s_layout.count = count;

    for (int i = 0; i < count; ++i)
    {
        const Hash category = resolveComponentCategory(ped, i);
        if (isOutfitCategory(category))
        {
            s_layout.outfitCategory[s_layout.outfitCount] = category;
            s_layout.outfit[s_layout.outfitCount++] = i;
        }
        else if (category == h.masks)
            s_layout.maskSlots[s_layout.maskCount++] = i;
        else if (category == h.neckwear || category == h.neckerchiefs)
            s_layout.neckSlots[s_layout.neckCount++] = i;
    }
}

static const PedLayout& layoutFor(Ped ped, Hash model, DWORD now)
{
    if (!s_layout.valid || s_layout.ped != ped || s_layout.model != model ||
        elapsedAtLeast(now, s_layout.scannedAt, kLayoutRescanMs))
    {
        rebuildLayout(ped, model, now);
    }
    return s_layout;
}

// ---------------------------------------------------------------------------
// Appearance sampling (mask state + clothing signature), debounced.
// ---------------------------------------------------------------------------
struct AppearanceSample
{
    bool   valid = false;
    Ped    ped = 0;
    DWORD  at = 0;
    bool   masked = false;
    UINT64 clothing = 0;        // instantaneous
    UINT64 stableClothing = 0;  // debounced, used by the state machine
};

static AppearanceSample s_app;
static UINT64 s_clothingCandidate = 0;
static int    s_clothingHits = 0;
static UINT64 s_clothingStable = 0;
static bool   s_clothingStableValid = false;
static bool   s_maskCategoryWarned = false;

static void resetAppearanceDebounce()
{
    s_clothingCandidate = 0;
    s_clothingHits = 0;
    s_clothingStable = 0;
    s_clothingStableValid = false;
}

static bool detectMasked(Ped ped, const PedLayout& lay)
{
    const GameHashes& h = hashes();

    if (PED::_IS_META_PED_USING_COMPONENT(ped, h.masks))
        return true;

    if (lay.maskCount > 0)
    {
        // Preserve original behaviour: a "masks" category slot counts as worn.
        // If the slot is empty this can latch masked=true forever, so make it
        // diagnosable without changing the detection result.
        if (!s_maskCategoryWarned)
        {
            for (int i = 0; i < lay.maskCount; ++i)
            {
                Hash component = 0, wearableState = 0;
                if (!getShopItemComponent(ped, lay.maskSlots[i], component, wearableState))
                {
                    s_maskCategoryWarned = true;
                    logLine("MASK_SLOT_EMPTY_CATEGORY_MASKS index=%d (reported as masked)", lay.maskSlots[i]);
                }
            }
        }
        return true;
    }

    for (int i = 0; i < lay.neckCount; ++i)
    {
        Hash component = 0, wearableState = 0;
        getShopItemComponent(ped, lay.neckSlots[i], component, wearableState);
        if (wearableState == h.maskUp)
            return true;
    }
    return false;
}

static UINT64 buildClothingSignature(Ped ped, const PedLayout& lay)
{
    if (lay.outfitCount <= 0) return 0;

    UINT64 sig = 1469598103934665603ULL;
    bool hashedAny = false;

    for (int k = 0; k < lay.outfitCount; ++k)
    {
        const int i = lay.outfit[k];
        const Hash category = lay.outfitCategory[k];

        Hash component = 0, wearableState = 0;
        getShopItemComponent(ped, i, component, wearableState);

        Hash drawable = 0;
        Hash albedo = 0;
        Hash normal = 0;
        Hash material = 0;
        const bool hasAssetGuids = PED::GET_META_PED_ASSET_GUIDS(
            ped, i, &drawable, &albedo, &normal, &material) != FALSE;

        sig ^= static_cast<UINT64>(category);
        sig *= 1099511628211ULL;
        sig ^= static_cast<UINT64>(component);
        sig *= 1099511628211ULL;
        sig ^= static_cast<UINT64>(wearableState);
        sig *= 1099511628211ULL;
        if (hasAssetGuids)
        {
            sig ^= static_cast<UINT64>(drawable);
            sig *= 1099511628211ULL;
            sig ^= static_cast<UINT64>(albedo);
            sig *= 1099511628211ULL;
            sig ^= static_cast<UINT64>(normal);
            sig *= 1099511628211ULL;
            sig ^= static_cast<UINT64>(material);
            sig *= 1099511628211ULL;
        }

        if (component != 0 || drawable != 0 || albedo != 0 || normal != 0 || material != 0)
            hashedAny = true;
    }

    return hashedAny ? sig : 0;
}

static void updateClothingStability(UINT64 sig)
{
    if (!s_clothingStableValid || sig == s_clothingStable)
    {
        s_clothingStable = sig;
        s_clothingStableValid = true;
        s_clothingCandidate = sig;
        s_clothingHits = 0;
        return;
    }

    if (sig == s_clothingCandidate)
    {
        if (++s_clothingHits >= kAppearanceConfirmHits)
        {
            s_clothingStable = sig;
            s_clothingCandidate = sig;
            s_clothingHits = 0;
        }
    }
    else
    {
        s_clothingCandidate = sig;
        s_clothingHits = 1;
    }
}

static const AppearanceSample& sampleAppearance(Ped ped, DWORD now, bool force)
{
    if (!force && s_app.valid && s_app.ped == ped &&
        !elapsedAtLeast(now, s_app.at, kAppearanceSampleMs))
    {
        return s_app;
    }

    ++s_diag.appearanceSamples;

    if (!s_app.valid || s_app.ped != ped)
    {
        resetAppearanceDebounce();
        s_app = AppearanceSample();
    }

    const Hash model = ENTITY::GET_ENTITY_MODEL(ped);
    const PedLayout& lay = layoutFor(ped, model, now);

    s_app.valid = true;
    s_app.ped = ped;
    s_app.at = now;
    s_app.masked = detectMasked(ped, lay);
    s_app.clothing = buildClothingSignature(ped, lay);

    updateClothingStability(s_app.clothing);
    s_app.stableClothing = s_clothingStable;
    return s_app;
}

// ---------------------------------------------------------------------------
// Perception: cached threat list + line of sight.
// ---------------------------------------------------------------------------
struct Threat
{
    Ped  ped = 0;
    bool isCop = false;
    bool isInvestigating = false;
};

static Threat s_threats[kThreatCapacity];
static int    s_threatCount = 0;
static Ped    s_threatPed = 0;
static DWORD  s_threatScannedAt = 0;
static bool   s_threatScanValid = false;

static void refreshThreatList(Ped playerPed, DWORD now, bool force)
{
    if (!force && s_threatScanValid && s_threatPed == playerPed &&
        !elapsedAtLeast(now, s_threatScannedAt, kThreatRescanMs))
    {
        return;
    }

    s_threatScanValid = true;
    s_threatPed = playerPed;
    s_threatScannedAt = now;
    s_threatCount = 0;
    ++s_diag.threatScans;

    if (playerPed == 0 || !ENTITY::DOES_ENTITY_EXIST(playerPed) || ENTITY::IS_ENTITY_DEAD(playerPed))
        return;

    const GameHashes& h = hashes();
    const Vector3 origin = ENTITY::GET_ENTITY_COORDS(playerPed, TRUE, TRUE);
    const float maxDistSq = g_cfg.detectionRadius * g_cfg.detectionRadius;

    int peds[kPedScanCapacity] = {};
    int count = worldGetAllPeds(peds, kPedScanCapacity);
    if (count < 0) count = 0;
    if (count > kPedScanCapacity) count = kPedScanCapacity;

    for (int i = 0; i < count && s_threatCount < kThreatCapacity; ++i)
    {
        const Ped other = static_cast<Ped>(peds[i]);
        if (other == 0 || other == playerPed ||
            !ENTITY::DOES_ENTITY_EXIST(other) || ENTITY::IS_ENTITY_DEAD(other))
        {
            continue;
        }

        const bool isCop = PED::GET_PED_RELATIONSHIP_GROUP_HASH(other) == h.relCop;
        const bool isInvestigating = PED::_IS_PED_INVESTIGATING(other) != FALSE;
        const bool isCombatThreat = g_cfg.combatRevealsIdentity && PED::IS_PED_IN_COMBAT(other, playerPed) != FALSE;
        if (!isCop && !isInvestigating && !isCombatThreat)
            continue;

        const Vector3 otherCoords = ENTITY::GET_ENTITY_COORDS(other, TRUE, TRUE);
        const float dx = otherCoords.x - origin.x;
        const float dy = otherCoords.y - origin.y;
        const float dz = otherCoords.z - origin.z;
        if (dx * dx + dy * dy + dz * dz > maxDistSq)
            continue;

        Threat& t = s_threats[s_threatCount++];
        t.ped = other;
        t.isCop = isCop;
        t.isInvestigating = isInvestigating;
    }
}

// Forward-view test. -0.15 is a ~99 degree half-angle, i.e. "roughly facing".
// GET_ENTITY_FORWARD_VECTOR returns a unit vector for peds.
static bool isPedFacingTarget(Ped observer, const Vector3& observerPos, const Vector3& targetPos)
{
    const Vector3 forward = ENTITY::GET_ENTITY_FORWARD_VECTOR(observer);
    const float dx = targetPos.x - observerPos.x;
    const float dy = targetPos.y - observerPos.y;
    const float lenSq = dx * dx + dy * dy;
    if (lenSq < 1.0f) return true;

    const float invLen = 1.0f / sqrtf(lenSq);
    const float dot = (forward.x * dx + forward.y * dy) * invLen;
    return dot > -0.15f;
}

static bool isPlayerSeenByLawOrWitness(Ped playerPed, bool forceFreshCheck)
{
    static DWORD   s_lastCheckMs = 0;
    static bool    s_lastResult = false;
    static Ped     s_lastPlayerPed = 0;
    static Vector3 s_lastCoords = {};
    static bool    s_lastCoordsValid = false;

    const DWORD now = static_cast<DWORD>(MISC::GET_GAME_TIMER());
    const Vector3 playerCoords = ENTITY::GET_ENTITY_COORDS(playerPed, TRUE, TRUE);

    bool samePlace = false;
    if (s_lastCoordsValid)
    {
        const float dx = playerCoords.x - s_lastCoords.x;
        const float dy = playerCoords.y - s_lastCoords.y;
        const float dz = playerCoords.z - s_lastCoords.z;
        samePlace = (dx * dx + dy * dy + dz * dz) <= kTeleportSq;
    }

    if (!forceFreshCheck && s_lastPlayerPed == playerPed && s_lastCoordsValid && samePlace &&
        !elapsedAtLeast(now, s_lastCheckMs, kLosCacheMs))
    {
        return s_lastResult;
    }

    // A teleport invalidates both the threat list and the LOS cache.
    refreshThreatList(playerPed, now, forceFreshCheck || !samePlace);
    ++s_diag.losChecks;

    s_lastCheckMs = now;
    s_lastPlayerPed = playerPed;
    s_lastCoords = playerCoords;
    s_lastCoordsValid = true;

    const float maxDistSq = g_cfg.detectionRadius * g_cfg.detectionRadius;

    for (int i = 0; i < s_threatCount; ++i)
    {
        const Threat& t = s_threats[i];
        const Ped other = t.ped;

        if (other == 0 || other == playerPed ||
            !ENTITY::DOES_ENTITY_EXIST(other) || ENTITY::IS_ENTITY_DEAD(other))
        {
            continue;
        }

        const bool isCombatThreat = PED::IS_PED_IN_COMBAT(other, playerPed) != FALSE;
        const bool isLawOrInvestigator =
            t.isCop || t.isInvestigating || (g_cfg.combatRevealsIdentity && isCombatThreat);
        if (!isLawOrInvestigator)
            continue;

        const Vector3 otherCoords = ENTITY::GET_ENTITY_COORDS(other, TRUE, TRUE);
        const float dx = playerCoords.x - otherCoords.x;
        const float dy = playerCoords.y - otherCoords.y;
        const float dz = playerCoords.z - otherCoords.z;
        if (dx * dx + dy * dy + dz * dz > maxDistSq)
            continue;

        if (!isCombatThreat && !isPedFacingTarget(other, otherCoords, playerCoords))
            continue;

        // Trace type 17 is the carried-over value from the original version.
        // It is a script-trace mask; not independently verified here.
        if (ENTITY::HAS_ENTITY_CLEAR_LOS_TO_ENTITY(other, playerPed, 17))
        {
            s_lastResult = true;
            return true;
        }
    }

    s_lastResult = false;
    return false;
}

// ---------------------------------------------------------------------------
// Law suppression pass (silence + optional task clear).
//
// The original ran two independent full ped scans at 4 Hz and 2 Hz and the
// task-clear pass had no distance filter at all: every cop in the world that
// was in combat with the player had its task queue wiped every 500 ms.
// This version reuses the cached threat list and bounds everything by
// DetectionRadius.
// ---------------------------------------------------------------------------
// Peds whose task queue was already cleared for the current disguise.
// Clearing the same cop every 500 ms resets their AI forever: the law response
// never completes, the incident never closes, and the wanted level stays
// pinned. Clear each engaged cop at most once per disguise instead.
static Ped s_taskClearedPeds[kThreatCapacity] = {};
static int s_taskClearedCount = 0;

static bool wasTaskCleared(Ped ped)
{
    for (int i = 0; i < s_taskClearedCount; ++i)
    {
        if (s_taskClearedPeds[i] == ped)
            return true;
    }
    return false;
}

static void rememberTaskCleared(Ped ped)
{
    if (s_taskClearedCount < kThreatCapacity)
        s_taskClearedPeds[s_taskClearedCount++] = ped;
}

static void runLawSuppressionPass(Ped playerPed, DWORD now, bool clearTasks)
{
    refreshThreatList(playerPed, now, false);
    ++s_diag.lawPasses;
    if (s_threatCount <= 0)
        return;

    const Vector3 me = ENTITY::GET_ENTITY_COORDS(playerPed, TRUE, TRUE);
    const float maxDistSq = g_cfg.detectionRadius * g_cfg.detectionRadius;

    int silenced = 0;
    int cleared = 0;

    for (int i = 0; i < s_threatCount; ++i)
    {
        const Threat& t = s_threats[i];
        const Ped other = t.ped;

        if (other == 0 || other == playerPed ||
            !ENTITY::DOES_ENTITY_EXIST(other) || ENTITY::IS_ENTITY_DEAD(other))
        {
            continue;
        }

        const Vector3 otherCoords = ENTITY::GET_ENTITY_COORDS(other, TRUE, TRUE);
        const float dx = otherCoords.x - me.x;
        const float dy = otherCoords.y - me.y;
        const float dz = otherCoords.z - me.z;
        if (dx * dx + dy * dy + dz * dz > maxDistSq)
            continue;

        AUDIO::STOP_PED_SPEAKING(other, TRUE);
        AUDIO::STOP_CURRENT_PLAYING_AMBIENT_SPEECH(other, 0);
        ++silenced;

        if (clearTasks && t.isCop &&
            !wasTaskCleared(other) &&
            PED::IS_PED_IN_COMBAT(other, playerPed) != FALSE)
        {
            TASK::CLEAR_PED_TASKS(other, TRUE, FALSE);
            TASK::CLEAR_PED_SECONDARY_TASK(other);
            rememberTaskCleared(other);
            ++cleared;
        }
    }

    // Only log when the outcome changes: this used to print an identical line
    // every second for the whole disguise.
    static int s_lastSilenced = -1;
    static int s_lastCleared = -1;
    static int s_lastTotal = -1;
    if (silenced != s_lastSilenced || cleared != s_lastCleared || s_taskClearedCount != s_lastTotal)
    {
        s_lastSilenced = silenced;
        s_lastCleared = cleared;
        s_lastTotal = s_taskClearedCount;
        logLine("LAW_PASS silenced=%d cleared=%d totalCleared=%d", silenced, cleared, s_taskClearedCount);
    }
}

// ---------------------------------------------------------------------------
// Disguise state machine
// ---------------------------------------------------------------------------
struct DisguiseState
{
    // Episode
    bool   incidentTracked = false;
    bool   identityRevealed = false;
    bool   baselineValid = false;
    int    cleanBountyBaseline = 0;
    int    savedBounty = 0;

    // Reported (what the law knows you as)
    UINT64 reportedClothingSig = 0;
    Ped    reportedMount = 0;
    Hash   reportedMountModel = 0;
    UINT64 revealedClothingSig = 0;

    // Native suppression bookkeeping (must mirror what we actually applied)
    bool   everyoneIgnoreActive = false;
    bool   lawSenseSuppressed = false;

    // Flicker bridge
    DWORD  lastActiveMs = 0;
    bool   hasLastActive = false;

    UINT64 prevClothingSig = 0;
    bool   prevMasked = false;

    // Evasion / escape
    bool   evasionActive = false;
    bool   evasionLockedOut = false;   // disguise failed this episode; do not re-arm
    Timer  disguiseRun;
    Timer  escapeCountdown;
    Timer  escapeGrace;
    int    escapeAttempts = 0;
    int    wantedAtDisguiseStart = -1;
    DWORD  episodeStartMs = 0;
    int    episodeMaxWanted = 0;

    // Periodic work
    Timer  lawPass;
    Timer  pursuitBreak;
    Timer  suppressionRefresh;

    // Bounty reconciliation
    Timer  bountyDrop;
    int    bountyDropValue = 0;
};

static DisguiseState s_state;
static bool         s_wasCleanLogged = false;
static bool         s_clothingWarned = false;
static bool         s_suppressStuckLogged = false;
static Timer        s_heartbeat;

struct DisguisePose
{
    Ped  mount = 0;
    Hash mountModel = 0;
    bool reportedMountExists = false;
    bool matchesOutfit = false;
    bool matchesMount = false;
    bool outfitMismatch = false;
    bool mountMismatch = false;
};

// Last evaluated pose, kept for the diagnostic report.
static DisguisePose s_lastPose;

static int readBounty(Player player)
{
    const int value = LAW::GET_BOUNTY(player);
    return value < 0 ? 0 : value;   // -1 means "unknown/none"; never a real number
}

static void setDisguisePerceptionSuppression(Player player, bool suppress, DWORD now)
{
    if (!suppress)
    {
        if (s_state.everyoneIgnoreActive)
        {
            PLAYER::SET_EVERYONE_IGNORE_PLAYER(player, FALSE);
            s_state.everyoneIgnoreActive = false;
            logLine("IGNORE player=%u ignore=0", player);
        }
        if (s_state.lawSenseSuppressed)
        {
            LAW::SET_LAW_SENSE_RANGE_MODIFIER(player, 1.0f);
            s_state.lawSenseSuppressed = false;
            logLine("LAW_SENSE player=%u suppressed=0 modifier=1.00", player);
        }
        return;
    }

    // SET_EVERYONE_IGNORE_PLAYER is re-asserted every frame so another script
    // cannot silently clear it while we believe the disguise is active.
    PLAYER::SET_EVERYONE_IGNORE_PLAYER(player, TRUE);
    if (!s_state.everyoneIgnoreActive)
    {
        s_state.everyoneIgnoreActive = true;
        logLine("IGNORE player=%u ignore=1", player);
    }

    // Whether SET_LAW_SENSE_RANGE_MODIFIER is sticky is not verifiable from the
    // header, so re-assert it on a slow cadence instead of on transitions only.
    // 0.0f is intentional: the old comment claimed 0.25f but the code used 0.0f
    // and that is the behaviour users tuned against.
    if (s_state.suppressionRefresh.due(now, kLawModifierReapplyMs))
    {
        LAW::SET_LAW_SENSE_RANGE_MODIFIER(player, 0.0f);
        if (!s_state.lawSenseSuppressed)
        {
            s_state.lawSenseSuppressed = true;
            logLine("LAW_SENSE player=%u suppressed=1 modifier=0.00", player);
        }
    }
}

static void resetEpisodeState()
{
    s_state.incidentTracked = false;
    s_state.identityRevealed = false;
    s_state.reportedClothingSig = 0;
    s_state.reportedMount = 0;
    s_state.reportedMountModel = 0;
    s_state.revealedClothingSig = 0;
    s_state.hasLastActive = false;
    s_state.lastActiveMs = 0;
    s_state.evasionActive = false;
    s_state.evasionLockedOut = false;
    s_taskClearedCount = 0;
    s_suppressStuckLogged = false;
    s_state.disguiseRun.reset();
    s_state.escapeCountdown.reset();
    s_state.escapeGrace.reset();
    s_state.escapeAttempts = 0;
    s_state.wantedAtDisguiseStart = -1;
    s_state.lawPass.reset();
    s_state.pursuitBreak.reset();
    s_state.bountyDrop.reset();
    s_state.bountyDropValue = 0;
    // everyoneIgnoreActive / lawSenseSuppressed are owned by
    // setDisguisePerceptionSuppression and must not be cleared here.
}

static void endEpisode(Player player, const char* reason, DWORD now)
{
    const bool wasTracked = s_state.incidentTracked;
    const bool worthArchiving =
        wasTracked &&
        (s_state.identityRevealed || s_state.disguiseRun.valid || s_state.escapeAttempts > 0);

    if (wasTracked)
    {
        logI("STATE", "EPISODE_END reason=%s durationMs=%lu maxWanted=%d revealed=%d evasion=%d locked=%d escapes=%d heldMs=%lu",
            reason,
            static_cast<unsigned long>(now - s_state.episodeStartMs),
            s_state.episodeMaxWanted,
            s_state.identityRevealed ? 1 : 0,
            s_state.evasionActive ? 1 : 0,
            s_state.evasionLockedOut ? 1 : 0,
            s_state.escapeAttempts,
            static_cast<unsigned long>(s_state.disguiseRun.elapsed(now)));
    }

    setDisguisePerceptionSuppression(player, false, now);

    // Archive before the reset so the report shows the episode's final decision
    // state (revealed / evasion / escapes), not the zeroed state.
    if (worthArchiving)
        dumpReport(reason);

    resetEpisodeState();
    WantedGlobals::restore();
}

static void transitionToClean(Player player, bool maskedNow, UINT64 clothingNow, DWORD now)
{
    endEpisode(player, "clean", now);

    const int bounty = readBounty(player);
    s_state.cleanBountyBaseline = bounty;
    s_state.savedBounty = bounty;
    s_state.baselineValid = true;

    s_state.prevMasked = maskedNow;
    s_state.prevClothingSig = clothingNow;
    s_wasCleanLogged = false;

    // Liveness only; the STATE fingerprint already logs every real transition.
    if (s_heartbeat.due(now, 60000))
    {
        logI("HB", "clean masked=%d clothing=%016llX bounty=%d baseline=%d frames=%llu",
            maskedNow ? 1 : 0,
            static_cast<unsigned long long>(clothingNow),
            bounty,
            s_state.cleanBountyBaseline,
            static_cast<unsigned long long>(s_diag.frames));
    }
}

// Flicker bridge: the wanted state just dropped, but an incident was active a
// moment ago. Hold the disguise instead of tearing it down and re-arming it,
// which used to make the HUD flicker between anonymous and known.
static void holdDuringFlicker(Player player, bool maskedNow, UINT64 clothingNow, DWORD now)
{
    setDisguisePerceptionSuppression(player, s_state.everyoneIgnoreActive, now);
    s_state.prevMasked = maskedNow;
    s_state.prevClothingSig = clothingNow;
}

static void holdDuringEscapeGrace(Player player, bool maskedNow, UINT64 clothingNow, DWORD now)
{
    setDisguisePerceptionSuppression(player, true, now);
    PLAYER::SUPPRESS_WITNESSES_CALLING_POLICE_THIS_FRAME(player);
    LAW::_SET_BOUNTY_HUNTER_PURSUIT_CLEARED();
    if (g_cfg.hideIdentity)
        WantedGlobals::apply();
    else
        WantedGlobals::restore();

    s_state.prevMasked = maskedNow;
    s_state.prevClothingSig = clothingNow;
}

static void recordCurrentMount(Ped playerPed, Ped& outMount, Hash& outModel)
{
    outMount = 0;
    outModel = 0;
    if (PED::IS_PED_ON_MOUNT(playerPed))
    {
        Ped mount = PED::GET_MOUNT(playerPed);
        if (mount != 0 && ENTITY::DOES_ENTITY_EXIST(mount) && !ENTITY::IS_ENTITY_DEAD(mount))
        {
            outMount = mount;
            outModel = ENTITY::GET_ENTITY_MODEL(mount);
        }
    }
}

static void ensureEpisodeStarted(Player player, Ped playerPed, int wantedLevel, bool lawIncidentActive,
                                 bool maskedNow, UINT64 clothingNow, bool seenByLaw, DWORD now)
{
    if (s_state.incidentTracked)
        return;

    s_state.incidentTracked = true;
    s_state.episodeStartMs = now;
    s_state.episodeMaxWanted = wantedLevel;
    ++s_diag.episodes;

    // Fresh episode: forget the previous one entirely.
    s_state.reportedClothingSig = clothingNow;
    s_state.reportedMount = 0;
    s_state.reportedMountModel = 0;
    s_state.revealedClothingSig = 0;
    s_state.evasionActive = false;
    s_state.escapeAttempts = 0;
    s_state.disguiseRun.reset();
    s_state.escapeCountdown.reset();
    s_state.escapeGrace.reset();
    s_state.bountyDrop.reset();
    s_state.bountyDropValue = 0;

    s_state.identityRevealed = !maskedNow && seenByLaw;
    if (s_state.identityRevealed && clothingNow != 0)
        s_state.revealedClothingSig = clothingNow;

    const int currentBounty = readBounty(player);

    // First observation of the world sets the baseline even if we load straight
    // into a wanted state; otherwise a pre-existing bounty would be rolled back
    // to 0 on the first active frame.
    if (!s_state.baselineValid)
    {
        s_state.cleanBountyBaseline = currentBounty;
        s_state.baselineValid = true;
    }

    s_state.savedBounty = (!s_state.identityRevealed && s_state.cleanBountyBaseline <= currentBounty)
        ? s_state.cleanBountyBaseline
        : currentBounty;

    if (seenByLaw)
        recordCurrentMount(playerPed, s_state.reportedMount, s_state.reportedMountModel);

    logLine("WANTED_START wanted=%d incident=%d masked=%d clothing=%016llX seen=%d identityRevealed=%d baseline=%d saved=%d mount=%d model=%08X",
        wantedLevel,
        lawIncidentActive ? 1 : 0,
        maskedNow ? 1 : 0,
        static_cast<unsigned long long>(clothingNow),
        seenByLaw ? 1 : 0,
        s_state.identityRevealed ? 1 : 0,
        s_state.cleanBountyBaseline,
        s_state.savedBounty,
        s_state.reportedMount,
        s_state.reportedMountModel);

    WantedGlobals::probeState("incident_start");
}

static void warnIfClothingUnknown(UINT64 clothingNow)
{
    if (s_clothingWarned || clothingNow != 0)
        return;
    s_clothingWarned = true;
    logLine("CLOTHING_SIGNATURE_ZERO outfit matching disabled until components resolve");
    logAnomaly(kAnomClothingUnknown,
        "clothing signature is 0; outfit-based disguise cannot arm until components resolve");
}

static void recoverReportedClothing(UINT64 clothingNow)
{
    if (!s_state.incidentTracked || clothingNow == 0 || s_state.reportedClothingSig != 0)
        return;
    if (s_state.identityRevealed || s_state.evasionActive)
        return;

    s_state.reportedClothingSig = clothingNow;
    logLine("CLOTHING_SIGNATURE_RECOVERED clothing=%016llX", static_cast<unsigned long long>(clothingNow));
}

static void maybeRevealIdentity(int wantedLevel, bool maskedNow, bool unmaskedThisTick,
                                UINT64 clothingNow, bool seenByLaw)
{
    if (s_state.identityRevealed || maskedNow || !seenByLaw || clothingNow == 0)
        return;

    // While a fresh outfit/mount disguise holds, being seen is expected and must
    // not reveal the player (that is the whole point of EvadeByChangingClothes).
    // The one exception is pulling the mask off in plain sight, which the mod
    // documents as blowing cover.
    if (s_state.evasionActive && !unmaskedThisTick)
        return;

    s_state.identityRevealed = true;
    s_state.revealedClothingSig = clothingNow;
    ++s_diag.reveals;
    logLine("IDENTITY_REVEALED wanted=%d seen=1 masked=0 unmask=%d clothing=%016llX reported=%016llX",
        wantedLevel,
        unmaskedThisTick ? 1 : 0,
        static_cast<unsigned long long>(clothingNow),
        static_cast<unsigned long long>(s_state.reportedClothingSig));

    WantedGlobals::probeState("reveal");
}

static DisguisePose evaluatePose(Ped playerPed, UINT64 clothingNow, bool seenByLaw)
{
    DisguisePose pose;

    recordCurrentMount(playerPed, pose.mount, pose.mountModel);

    pose.matchesOutfit =
        (clothingNow != 0 && clothingNow == s_state.reportedClothingSig);

    // Late mount capture: the player was on foot when the incident started and
    // mounted up while still matching the reported outfit.
    if (g_cfg.trackMountDisguise && seenByLaw && !s_state.evasionActive &&
        pose.matchesOutfit && s_state.reportedMount == 0 && pose.mount != 0)
    {
        s_state.reportedMount = pose.mount;
        s_state.reportedMountModel = pose.mountModel;
        logLine("MOUNT_LATE_CAPTURE mount=%d model=%08X", pose.mount, pose.mountModel);
    }

    // Handles are recycled: DOES_ENTITY_EXIST alone can be true for a different
    // entity after the reported mount despawned. The model check is what makes
    // a match meaningful.
    pose.reportedMountExists =
        s_state.reportedMount != 0 &&
        ENTITY::DOES_ENTITY_EXIST(s_state.reportedMount) &&
        !ENTITY::IS_ENTITY_DEAD(s_state.reportedMount);

    pose.matchesMount =
        g_cfg.trackMountDisguise &&
        pose.reportedMountExists &&
        pose.mount == s_state.reportedMount &&
        pose.mountModel == s_state.reportedMountModel;

    const bool mountTracked = g_cfg.trackMountDisguise && s_state.reportedMount != 0;

    pose.outfitMismatch =
        clothingNow != 0 &&
        s_state.reportedClothingSig != 0 &&
        !pose.matchesOutfit;

    pose.mountMismatch =
        mountTracked &&
        pose.mount != 0 &&
        !pose.matchesMount;

    return pose;
}

// A reveal that happened while the clothing signature was unknown (0) must not
// arm the "changed outfit since reveal" test: revealedClothingSig == 0 would
// otherwise make any later known outfit look like a change.
static void latchRevealSignature(UINT64 clothingNow)
{
    if (!s_state.identityRevealed || s_state.revealedClothingSig != 0 || clothingNow == 0)
        return;

    s_state.revealedClothingSig = clothingNow;
    logLine("REVEAL_SIG_LATCHED clothing=%016llX", static_cast<unsigned long long>(clothingNow));
}

static void maybeResetRevealByOutfit(const DisguisePose& pose, UINT64 clothingNow, bool seenByLaw)
{
    if (!s_state.identityRevealed || seenByLaw)
        return;
    if (!pose.outfitMismatch)
        return;
    if (s_state.revealedClothingSig == 0 || clothingNow == 0)
        return;
    if (clothingNow == s_state.revealedClothingSig)
        return;

    s_state.identityRevealed = false;
    s_state.evasionActive = true;
    s_state.savedBounty = s_state.cleanBountyBaseline;
    s_state.disguiseRun.reset();
    s_state.escapeCountdown.reset();
    s_state.escapeAttempts = 0;

    logLine("IDENTITY_RESET_BY_OUTFIT clothing=%016llX reported=%016llX baseline=%d",
        static_cast<unsigned long long>(clothingNow),
        static_cast<unsigned long long>(s_state.reportedClothingSig),
        s_state.cleanBountyBaseline);
}

static bool updateEvasionState(const DisguisePose& pose, bool seenByLaw)
{
    // A disguise that already failed this episode (expired or could not shake
    // the pursuit) must not re-arm itself while the same incident is running,
    // otherwise suppression becomes a one-way trap.
    if (s_state.evasionLockedOut)
    {
        s_state.evasionActive = false;
        return false;
    }

    const bool mismatch = pose.outfitMismatch || pose.mountMismatch;

    if (g_cfg.evadeByChangingClothes && !s_state.identityRevealed && !seenByLaw && mismatch)
    {
        s_state.evasionActive = true;
    }

    // Do not activate disguise suppression merely because clothingNow == 0;
    // require an actual outfit or mount mismatch.
    return
        g_cfg.evadeByChangingClothes &&
        !s_state.identityRevealed &&
        s_state.evasionActive &&
        mismatch;
}

static void applyDisguiseSuppression(Player player, Ped playerPed, DWORD now, bool active, int wantedLevel)
{
    if (!active)
    {
        setDisguisePerceptionSuppression(player, false, now);
        if (s_state.evasionActive && s_state.disguiseRun.valid)
            logLine("EVASION_END elapsedMs=%lu", static_cast<unsigned long>(s_state.disguiseRun.elapsed(now)));
        s_state.evasionActive = false;
        s_state.disguiseRun.reset();
        s_state.escapeCountdown.reset();
        s_state.escapeAttempts = 0;
        s_state.lawPass.reset();
        s_state.pursuitBreak.reset();
        return;
    }

    if (s_state.disguiseRun.beginIfIdle(now))
    {
        s_taskClearedCount = 0;
        s_suppressStuckLogged = false;
        s_state.wantedAtDisguiseStart = wantedLevel;
        logI("STATE", "DISGUISE_START delayMs=%d graceMs=%d maxMs=%d wanted=%d",
            g_cfg.disguiseEscapeDelayMs, g_cfg.disguiseEscapeGraceMs, g_cfg.disguiseMaxDurationMs, wantedLevel);
    }

    // Hard safety bound. While suppression is active the game can keep an
    // incident "found" indefinitely (the player is standing in the open, law AI
    // is muted, and SET_EVERYONE_IGNORE_PLAYER stops the search state machine
    // from ever completing). Without this bound the disguise becomes a one-way
    // trap: wanted level pinned, world ignoring the player, no cleanup.
    if (g_cfg.disguiseMaxDurationMs > 0 &&
        s_state.disguiseRun.reached(now, static_cast<DWORD>(g_cfg.disguiseMaxDurationMs)))
    {
        logW("STATE", "DISGUISE_EXPIRED elapsedMs=%lu wanted=%d (releasing suppression, lockout until clean)",
            static_cast<unsigned long>(s_state.disguiseRun.elapsed(now)),
            wantedLevel);

        // Archive the state before it is torn down: the report is the evidence
        // for why the bound fired.
        dumpReport("disguise_expired");

        s_state.evasionLockedOut = true;
        s_state.evasionActive = false;
        setDisguisePerceptionSuppression(player, false, now);
        s_state.disguiseRun.reset();
        s_state.escapeCountdown.reset();
        s_state.escapeAttempts = 0;
        s_state.lawPass.reset();
        s_state.pursuitBreak.reset();
        return;
    }

    setDisguisePerceptionSuppression(player, true, now);
    PLAYER::SUPPRESS_WITNESSES_CALLING_POLICE_THIS_FRAME(player);

    // The game still treats a nearby player as "found" even when law AI is
    // ignoring them, so the wanted timer can stall forever. After the
    // configured delay, simulate losing the trail by force-clearing the
    // pursuit. Retries are bounded by DisguiseMaxDurationMs, not by a fixed
    // attempt count: capping attempts left the player stuck at wanted=1 forever.
    if (g_cfg.disguiseEscapeDelayMs > 0)
    {
        s_state.escapeCountdown.beginIfIdle(now);
        if (s_state.escapeCountdown.reached(now, static_cast<DWORD>(g_cfg.disguiseEscapeDelayMs)))
        {
            ++s_state.escapeAttempts;
            ++s_diag.escapeTimeouts;
            logLine("DISGUISE_ESCAPE_TIMEOUT attempt=%d elapsedMs=%lu wanted=%d",
                s_state.escapeAttempts,
                static_cast<unsigned long>(s_state.disguiseRun.elapsed(now)),
                wantedLevel);

            LAW::_SET_BOUNTY_HUNTER_PURSUIT_CLEARED();
            s_state.escapeGrace.restart(now);
            s_state.escapeCountdown.restart(now);
        }
    }

    if (s_state.lawPass.due(now, kLawPassIntervalMs))
    {
        const bool clearTasks =
            g_cfg.breakActivePursuit && s_state.pursuitBreak.due(now, kPursuitBreakMs);
        runLawSuppressionPass(playerPed, now, clearTasks);
    }
}

static void applyBountyPolicy(Player player, DWORD now)
{
    const int current = readBounty(player);

    if (s_state.identityRevealed)
    {
        s_state.savedBounty = current;
        s_state.bountyDrop.reset();
        return;
    }

    if (!g_cfg.bountyRollback)
    {
        s_state.savedBounty = current;
        s_state.bountyDrop.reset();
        return;
    }

    if (current > s_state.savedBounty)
    {
        ++s_diag.bountyClamps;
        logLine("BOUNTY_CLAMP current=%d saved=%d baseline=%d",
            current, s_state.savedBounty, s_state.cleanBountyBaseline);
        if (s_state.savedBounty <= 0)
            LAW::CLEAR_BOUNTY(player);
        else
            LAW::SET_BOUNTY(player, s_state.savedBounty);
        s_state.bountyDrop.reset();
        return;
    }

    if (current < s_state.savedBounty)
    {
        // A single frame of 0 (or a lower value) must not erase the saved
        // bounty. Only adopt a reduction that persists.
        if (!s_state.bountyDrop.valid || s_state.bountyDropValue != current)
        {
            s_state.bountyDrop.restart(now);
            s_state.bountyDropValue = current;
            return;
        }
        if (s_state.bountyDrop.reached(now, kPaidBountyConfirmMs))
        {
            logLine("BOUNTY_RECONCILED saved=%d -> %d (paid/pardoned)", s_state.savedBounty, current);
            s_state.savedBounty = current;
            s_state.bountyDrop.reset();
        }
        return;
    }

    s_state.bountyDrop.reset();
}

static void applyIdentityPolicy()
{
    if (g_cfg.hideIdentity && !s_state.identityRevealed)
        WantedGlobals::apply();
    else
        WantedGlobals::restore();
}

// ---------------------------------------------------------------------------
// Diagnostic report bundle.
//
// This is the "don't make the user describe it" mechanism: every report states
// the full decision context, the counters and the recent event history, so a
// bug can be diagnosed from the log alone.
// ---------------------------------------------------------------------------
static void dumpReport(const char* reason)
{
    ++s_diag.reports;

    const DWORD uptimeMs = s_logSessionStart ? (GetTickCount() - s_logSessionStart) : 0;
    const UINT64 frames = (s_diag.frames > 0) ? s_diag.frames : 1;

    logI("REPORT", "==== BEGIN reason=%s version=%s ====", reason, kModVersion);
    logI("REPORT", "session uptimeMs=%lu frames=%llu lines=%llu reports=%llu",
        static_cast<unsigned long>(uptimeMs),
        static_cast<unsigned long long>(s_diag.frames),
        static_cast<unsigned long long>(s_logLines),
        static_cast<unsigned long long>(s_diag.reports));

    logI("REPORT", "perf avgUpdateUs=%llu maxUpdateUs=%llu slowFrames=%llu threatScans=%llu losChecks=%llu appearanceSamples=%llu lawPasses=%llu",
        static_cast<unsigned long long>((s_diag.msSum * 1000.0) / static_cast<double>(frames)),
        static_cast<unsigned long long>(s_diag.msMax * 1000.0),
        static_cast<unsigned long long>(s_diag.slowFrames),
        static_cast<unsigned long long>(s_diag.threatScans),
        static_cast<unsigned long long>(s_diag.losChecks),
        static_cast<unsigned long long>(s_diag.appearanceSamples),
        static_cast<unsigned long long>(s_diag.lawPasses));

    logI("REPORT", "counters episodes=%llu reveals=%llu escapeTimeouts=%llu bountyClamps=%llu anomalies=%llu",
        static_cast<unsigned long long>(s_diag.episodes),
        static_cast<unsigned long long>(s_diag.reveals),
        static_cast<unsigned long long>(s_diag.escapeTimeouts),
        static_cast<unsigned long long>(s_diag.bountyClamps),
        static_cast<unsigned long long>(s_diag.anomalies));

    logI("REPORT", "episode tracked=%d revealed=%d baselineValid=%d baseline=%d saved=%d evasion=%d lockedOut=%d escapeAttempts=%d",
        s_state.incidentTracked ? 1 : 0,
        s_state.identityRevealed ? 1 : 0,
        s_state.baselineValid ? 1 : 0,
        s_state.cleanBountyBaseline,
        s_state.savedBounty,
        s_state.evasionActive ? 1 : 0,
        s_state.evasionLockedOut ? 1 : 0,
        s_state.escapeAttempts);

    logI("REPORT", "appearance masked=%d stableClothing=%016llX reportedClothing=%016llX revealedClothing=%016llX",
        s_app.masked ? 1 : 0,
        static_cast<unsigned long long>(s_app.stableClothing),
        static_cast<unsigned long long>(s_state.reportedClothingSig),
        static_cast<unsigned long long>(s_state.revealedClothingSig));

    logI("REPORT", "pose matchOutfit=%d matchMount=%d outfitMismatch=%d mountMismatch=%d mount=%d model=%08X reportedMount=%d reportedModel=%08X",
        s_lastPose.matchesOutfit ? 1 : 0,
        s_lastPose.matchesMount ? 1 : 0,
        s_lastPose.outfitMismatch ? 1 : 0,
        s_lastPose.mountMismatch ? 1 : 0,
        s_lastPose.mount,
        s_lastPose.mountModel,
        s_state.reportedMount,
        s_state.reportedMountModel);

    logI("REPORT", "suppress ignore=%d lawSense=%d disguiseMs=%lu escapeGraceMs=%lu threatCount=%d copsCleared=%d",
        s_state.everyoneIgnoreActive ? 1 : 0,
        s_state.lawSenseSuppressed ? 1 : 0,
        static_cast<unsigned long>(s_state.disguiseRun.elapsed(s_logGameMs)),
        static_cast<unsigned long>(s_state.escapeGrace.elapsed(s_logGameMs)),
        s_threatCount,
        s_taskClearedCount);

    logI("REPORT", "wanted lastGameMs=%lu", static_cast<unsigned long>(s_logGameMs));
    logI("REPORT", "globals verdict=%s", WantedGlobals::verdictText());

    // Snapshot the ring before logging it: the RING lines themselves are pushed
    // into the ring, which would otherwise clobber entries not yet read.
    // Routine reports only replay the recent tail; anomalies and hotkey reports
    // get the full window because that is when context matters most.
    static RingEntry snap[kRingCapacity];
    const int ringLimit =
        (strcmp(reason, "anomaly") == 0 || strcmp(reason, "hotkey") == 0) ? 32 : 12;
    const int count = (s_ringCount < ringLimit) ? s_ringCount : ringLimit;
    for (int i = 0; i < count; ++i)
    {
        const int idx = (s_ringHead - count + i + kRingCapacity) % kRingCapacity;
        snap[i] = s_ring[idx];
    }

    logI("REPORT", "---- ring (oldest first, %d entries) ----", count);
    for (int i = 0; i < count; ++i)
    {
        logI("RING", "g=%lu f=%06llu %c/%-9s %s",
            static_cast<unsigned long>(snap[i].gameMs),
            static_cast<unsigned long long>(snap[i].frame),
            snap[i].level,
            snap[i].tag,
            snap[i].text);
    }
    logI("REPORT", "==== END reason=%s ====", reason);
}

static void drawDebugHud(const DisguisePose& pose, bool maskedNow, bool seenByLaw)
{
    if (!g_cfg.debugOverlay)
        return;

    char line[256] = {};
    snprintf(
        line,
        sizeof(line),
        "MaskedCustom | masked:%d seen:%d reportedOutfit:%d reportedMount:%d evasion:%d revealed:%d ignore:%d combatReveals:%d",
        maskedNow ? 1 : 0,
        seenByLaw ? 1 : 0,
        pose.matchesOutfit ? 1 : 0,
        pose.matchesMount ? 1 : 0,
        s_state.evasionActive ? 1 : 0,
        s_state.identityRevealed ? 1 : 0,
        s_state.everyoneIgnoreActive ? 1 : 0,
        g_cfg.combatRevealsIdentity ? 1 : 0);

    const char* gameText = MISC::VAR_STRING(10, "LITERAL_STRING", line);
    if (gameText != nullptr)
    {
        UIDEBUG::_BG_SET_TEXT_SCALE(0.26f, 0.26f);
        UIDEBUG::_BG_SET_TEXT_COLOR(255, 255, 255, 255);
        UIDEBUG::_BG_DISPLAY_TEXT(gameText, 0.018f, 0.018f);
    }
}

// ---------------------------------------------------------------------------
// Run-state fingerprint: logged only when it changes, which turns the log from
// a wall of identical TICK lines into a readable transition narrative.
// ---------------------------------------------------------------------------
struct RunSnapshot
{
    bool clean = false;
    bool masked = false;
    bool seen = false;
    bool revealed = false;
    bool evasion = false;
    bool locked = false;
    bool matchOutfit = false;
    bool matchMount = false;
    bool ignore = false;
    bool lawSense = false;
    int  wanted = 0;
};

static RunSnapshot s_lastSnap;
static bool        s_hasLastSnap = false;
static Timer       s_wantedStableTimer;
static int         s_wantedStableValue = -1;
static UINT64      s_clampsMark = 0;

static bool sameSnapshot(const RunSnapshot& a, const RunSnapshot& b)
{
    // 'seen' is deliberately NOT a trigger: line-of-sight flickers with the
    // observer's facing and produced ~100 near-identical STATE lines in one
    // session. It is still printed on the line whenever something else changes.
    return a.clean == b.clean &&
        a.masked == b.masked &&
        a.revealed == b.revealed &&
        a.evasion == b.evasion &&
        a.locked == b.locked &&
        a.matchOutfit == b.matchOutfit &&
        a.matchMount == b.matchMount &&
        a.ignore == b.ignore &&
        a.lawSense == b.lawSense &&
        a.wanted == b.wanted;
}

static RunSnapshot buildSnapshot(bool clean, bool masked, bool seen, int wanted)
{
    RunSnapshot s;
    s.clean = clean;
    s.masked = masked;
    s.seen = seen;
    s.wanted = wanted;
    s.revealed = s_state.identityRevealed;
    s.evasion = s_state.evasionActive;
    s.locked = s_state.evasionLockedOut;
    s.ignore = s_state.everyoneIgnoreActive;
    s.lawSense = s_state.lawSenseSuppressed;
    if (!clean)
    {
        s.matchOutfit = s_lastPose.matchesOutfit;
        s.matchMount = s_lastPose.matchesMount;
    }
    return s;
}

static void commitSnapshot(const RunSnapshot& snap)
{
    if (s_hasLastSnap && sameSnapshot(snap, s_lastSnap))
        return;

    s_lastSnap = snap;
    s_hasLastSnap = true;

    logI("STATE", "clean=%d wanted=%d masked=%d seen=%d revealed=%d evasion=%d locked=%d matchOutfit=%d matchMount=%d ignore=%d lawSense=%d",
        snap.clean ? 1 : 0,
        snap.wanted,
        snap.masked ? 1 : 0,
        snap.seen ? 1 : 0,
        snap.revealed ? 1 : 0,
        snap.evasion ? 1 : 0,
        snap.locked ? 1 : 0,
        snap.matchOutfit ? 1 : 0,
        snap.matchMount ? 1 : 0,
        snap.ignore ? 1 : 0,
        snap.lawSense ? 1 : 0);
}

// Measures update() with RAII so every return path (including the early
// mission/death exits) contributes to the frame-time statistics.
struct UpdateTimer
{
    LARGE_INTEGER start = {};

    UpdateTimer()
    {
        QueryPerformanceCounter(&start);
    }

    ~UpdateTimer()
    {
        LARGE_INTEGER end = {};
        QueryPerformanceCounter(&end);

        static LARGE_INTEGER freq = {};
        if (freq.QuadPart == 0)
            QueryPerformanceFrequency(&freq);
        if (freq.QuadPart <= 0)
            return;

        const double ms =
            static_cast<double>(end.QuadPart - start.QuadPart) * 1000.0 /
            static_cast<double>(freq.QuadPart);

        ++s_diag.frames;
        s_diag.msSum += ms;

        // The first ~2 s include config load and first-use natives; excluding
        // them keeps maxUpdateUs meaningful instead of pinned at the boot hitch.
        if (s_diag.frames > kPerfWarmupFrames)
        {
            if (ms > s_diag.msMax)
                s_diag.msMax = ms;

            if (ms > 8.0)
            {
                ++s_diag.slowFrames;
                if (s_diag.slowFrames <= 3)
                {
                    logAnomaly(kAnomFrameSpike, "update() took %.2f ms (budget 8 ms) frame=%llu",
                        ms, static_cast<unsigned long long>(s_diag.frames));
                }
            }
        }
    }
};

// ---------------------------------------------------------------------------
// Main update
// ---------------------------------------------------------------------------
static void update()
{
    UpdateTimer perf;

    s_logFrame = s_diag.frames + 1;

    if (!g_configLoaded)
        loadConfig();

    // On-demand diagnostic bundle. The keyboard handler only sets a flag; the
    // file is written here, on the script thread, so there is no cross-thread
    // file access.
    if (InterlockedExchange(&s_reportRequest, 0) != 0)
        dumpReport("hotkey");

    const Player player = PLAYER::PLAYER_ID();
    const Ped    playerPed = PLAYER::PLAYER_PED_ID();
    const DWORD  now = static_cast<DWORD>(MISC::GET_GAME_TIMER());

    s_logGameMs = now;

    if (playerPed == 0 || !ENTITY::DOES_ENTITY_EXIST(playerPed) || ENTITY::IS_ENTITY_DEAD(playerPed))
    {
        endEpisode(player, "dead", now);
        commitSnapshot(buildSnapshot(true, false, false, 0));
        return;
    }

    if (g_cfg.disableDuringMissions && MISC::GET_MISSION_FLAG())
    {
        endEpisode(player, "mission", now);
        commitSnapshot(buildSnapshot(true, false, false, 0));
        return;
    }

    const AppearanceSample& app = sampleAppearance(playerPed, now, false);
    const bool   maskedNow = app.masked;
    const UINT64 clothingNow = app.stableClothing;

    const int  wantedLevel = PLAYER::GET_PLAYER_WANTED_LEVEL(player);
    const bool lawIncidentActive = LAW::IS_LAW_INCIDENT_ACTIVE(player) != FALSE;
    const bool clean = (wantedLevel == 0 && !lawIncidentActive);

    // ---- clean / no incident -------------------------------------------
    if (clean)
    {
        if (s_state.incidentTracked && s_state.hasLastActive &&
            !elapsedAtLeast(now, s_state.lastActiveMs, static_cast<DWORD>(g_cfg.incidentGraceMs)))
        {
            holdDuringFlicker(player, maskedNow, clothingNow, now);
            drawDebugHud(DisguisePose(), maskedNow, false);
            commitSnapshot(buildSnapshot(true, maskedNow, false, 0));
            return;
        }

        if (s_state.escapeGrace.valid &&
            !s_state.escapeGrace.reached(now, static_cast<DWORD>(g_cfg.disguiseEscapeGraceMs)))
        {
            holdDuringEscapeGrace(player, maskedNow, clothingNow, now);
            drawDebugHud(DisguisePose(), maskedNow, false);
            commitSnapshot(buildSnapshot(true, maskedNow, false, 0));
            return;
        }
        s_state.escapeGrace.reset();

        transitionToClean(player, maskedNow, clothingNow, now);

        if (s_state.everyoneIgnoreActive)
            logAnomaly(kAnomIgnoreLeak, "everyone-ignore still set after the clean transition (suppression leak)");

        drawDebugHud(DisguisePose(), maskedNow, false);
        commitSnapshot(buildSnapshot(true, maskedNow, false, 0));
        return;
    }

    // ---- active incident ------------------------------------------------
    s_state.lastActiveMs = now;
    s_state.hasLastActive = true;

    if (!s_wasCleanLogged)
    {
        logLine("CLEAN_END masked=%d clothing=%016llX bounty=%d",
            maskedNow ? 1 : 0,
            static_cast<unsigned long long>(clothingNow),
            readBounty(player));
        s_wasCleanLogged = true;
    }

    warnIfClothingUnknown(clothingNow);

    const bool appearanceChanged =
        (maskedNow != s_state.prevMasked) || (clothingNow != s_state.prevClothingSig);

    // Mask removal must be detected against the *previous* sample, before the
    // comparison baseline is advanced.
    const bool unmaskedThisTick = s_state.prevMasked && !maskedNow;

    s_state.prevMasked = maskedNow;
    s_state.prevClothingSig = clothingNow;

    const bool seenByLaw = isPlayerSeenByLawOrWitness(playerPed, appearanceChanged);

    ensureEpisodeStarted(player, playerPed, wantedLevel, lawIncidentActive, maskedNow, clothingNow, seenByLaw, now);

    if (wantedLevel > s_state.episodeMaxWanted)
        s_state.episodeMaxWanted = wantedLevel;

    // Capture the globals in the "suspect described" state: the incident start
    // dump usually happens while the label buffer is still empty.
    {
        static int s_prevWanted = 0;
        if (wantedLevel > 0 && s_prevWanted == 0)
            WantedGlobals::probeState("wanted_up");
        s_prevWanted = wantedLevel;
    }

    recoverReportedClothing(clothingNow);
    maybeRevealIdentity(wantedLevel, maskedNow, unmaskedThisTick, clothingNow, seenByLaw);

    const DisguisePose pose = evaluatePose(playerPed, clothingNow, seenByLaw);
    s_lastPose = pose;

    latchRevealSignature(clothingNow);
    maybeResetRevealByOutfit(pose, clothingNow, seenByLaw);

    const bool wearingFreshDisguise = updateEvasionState(pose, seenByLaw);

    applyDisguiseSuppression(player, playerPed, now, wearingFreshDisguise, wantedLevel);

    if (appearanceChanged)
    {
        logLine("APPEARANCE_CHANGE masked=%d clothing=%016llX reported=%016llX seen=%d matchesOutfit=%d matchesMount=%d evasion=%d revealed=%d",
            maskedNow ? 1 : 0,
            static_cast<unsigned long long>(clothingNow),
            static_cast<unsigned long long>(s_state.reportedClothingSig),
            seenByLaw ? 1 : 0,
            pose.matchesOutfit ? 1 : 0,
            pose.matchesMount ? 1 : 0,
            s_state.evasionActive ? 1 : 0,
            s_state.identityRevealed ? 1 : 0);
    }

    applyBountyPolicy(player, now);
    applyIdentityPolicy();

    // ---- self-diagnosis -------------------------------------------------
    // Suppression that is held while the wanted level refuses to fall is the
    // exact failure that pinned a session at wanted=1 for 148 seconds. Logged
    // once per disguise: the previous version emitted this every frame and
    // produced 582 identical lines.
    if (s_state.everyoneIgnoreActive && s_state.disguiseRun.valid)
    {
        const DWORD heldMs = s_state.disguiseRun.elapsed(now);
        if (heldMs > 30000 && wantedLevel > 0 && wantedLevel >= s_state.wantedAtDisguiseStart &&
            !s_suppressStuckLogged)
        {
            s_suppressStuckLogged = true;
            logAnomaly(kAnomSuppressionStuck,
                "suppression held 30 s+ with wanted=%d (level at disguise start=%d, escapes=%d, maxDisguiseMs=%d)",
                wantedLevel,
                s_state.wantedAtDisguiseStart,
                s_state.escapeAttempts,
                g_cfg.disguiseMaxDurationMs);
        }
    }

    if (wantedLevel != s_wantedStableValue)
    {
        s_wantedStableValue = wantedLevel;
        s_wantedStableTimer.restart(now);
    }
    else if (wantedLevel > 0 && s_wantedStableTimer.reached(now, 90000))
    {
        s_wantedStableTimer.restart(now);
        logAnomaly(kAnomWantedPinned, "wanted level stayed at %d for 90 s while an episode was active", wantedLevel);
    }

    if (s_heartbeat.due(now, 15000))
    {
        logI("HB", "wanted=%d bounty=%d ignore=%d evasion=%d threats=%d frames=%llu maxUs=%llu",
            wantedLevel,
            readBounty(player),
            s_state.everyoneIgnoreActive ? 1 : 0,
            s_state.evasionActive ? 1 : 0,
            s_threatCount,
            static_cast<unsigned long long>(s_diag.frames),
            static_cast<unsigned long long>(s_diag.msMax * 1000.0));
    }

    {
        static Timer s_clampWindow;
        if (s_clampWindow.due(now, 60000))
        {
            const UINT64 delta = s_diag.bountyClamps - s_clampsMark;
            s_clampsMark = s_diag.bountyClamps;
            if (delta > 15)
                logAnomaly(kAnomBountyThrash, "%llu bounty clamps in 60 s (rollback fighting the game)",
                    static_cast<unsigned long long>(delta));
        }
    }

    commitSnapshot(buildSnapshot(false, maskedNow, seenByLaw, wantedLevel));
    drawDebugHud(pose, maskedNow, seenByLaw);
}

void main()
{
    while (true)
    {
        update();
        WAIT(0);
    }
}

void ScriptMain()
{
    srand(GetTickCount());
    main();
}

// ---------------------------------------------------------------------------
// Diagnostics hotkey (default F10, DiagnosticsHotkeyVk=121, 0 disables).
//
// The keyboard handler runs on the game's input thread, so it does nothing but
// raise a flag. update() writes the report on the script thread, where file
// access and natives are safe.
// ---------------------------------------------------------------------------
static void onKeyboard(DWORD key, WORD, BYTE, BOOL, BOOL, BOOL, BOOL isUpNow)
{
    if (!isUpNow)
        return;
    if (g_cfg.diagnosticsHotkeyVk == 0)
        return;
    if (key == g_cfg.diagnosticsHotkeyVk)
        InterlockedExchange(&s_reportRequest, 1);
}

BOOL WINAPI DllMain(HINSTANCE hInstance, DWORD reason, LPVOID)
{
    switch (reason)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hInstance);
        g_module = hInstance;
        keyboardHandlerRegister(onKeyboard);
        scriptRegister(hInstance, ScriptMain);
        break;
    case DLL_PROCESS_DETACH:
        // Order matters: stop new requests and the script thread before closing
        // the log file it may still be writing to. Wanted-state restoration
        // cannot be done from DllMain (natives are only legal on the script
        // thread); a live instance restores on its next clean frame or on the
        // next session's layout check.
        keyboardHandlerUnregister(onKeyboard);
        scriptUnregister(hInstance);
        dumpReport("shutdown");
        closeLog();
        break;
    }
    return TRUE;
}
