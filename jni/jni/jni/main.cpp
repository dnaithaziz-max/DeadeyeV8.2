#include <stdint.h>
#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>
#include <cleo.h>

MYMODCFGNAME(net.custom.deadeye, Deadeye 64bit, 1.0, Custom, Deadeye)

BEGIN_DEPLIST()
    ADD_DEPENDENCY(net.rusjj.aml)
END_DEPLIST()

static cleo_ifs_t* cleo = nullptr;
static bool gOpcodeRegistered = false;

static float gSlowMoSpeed = 0.25f;
static int   gMaxTargets = 4;
static int   gDurationTicks = 125;
static float gScanRadius = 55.0f;
static int   gHudWidgetID = 37;

static void LoadDeadeyeConfig()
{
    ConfigEntry* pSlowMo = cfg->Bind("SlowMoSpeed", 0.25f, "Settings");
    pSlowMo->Clamp(0.10f, 0.80f);
    gSlowMoSpeed = pSlowMo->GetFloat();
    delete pSlowMo;

    ConfigEntry* pMaxTargets = cfg->Bind("MaxTargets", 4, "Settings");
    pMaxTargets->Clamp(1, 4);
    gMaxTargets = pMaxTargets->GetInt();
    delete pMaxTargets;

    ConfigEntry* pDuration = cfg->Bind("DurationSeconds", 5, "Settings");
    pDuration->Clamp(1, 15);
    int durationSec = pDuration->GetInt();
    delete pDuration;

    ConfigEntry* pRadius = cfg->Bind("ScanRadius", 55.0f, "Settings");
    pRadius->Clamp(15.0f, 120.0f);
    gScanRadius = pRadius->GetFloat();
    delete pRadius;

    ConfigEntry* pWidget = cfg->Bind("HudWidgetID", 37, "Settings");
    pWidget->Clamp(1, 200);
    gHudWidgetID = pWidget->GetInt();
    delete pWidget;

    cfg->Save();

    float realMsPerTick = 10.0f / gSlowMoSpeed;
    gDurationTicks = (int)((durationSec * 1000.0f) / realMsPerTick);
    if (gDurationTicks < 10) gDurationTicks = 10;
}

static void Opcode_GetDeadeyeConfig(void* handle, uint32_t* ip, uint16_t opcode, const char* name)
{
    if (!cleo) return;
    cleo->GetPointerToScriptVar(handle)->f = gSlowMoSpeed;
    cleo->GetPointerToScriptVar(handle)->i = gMaxTargets;
    cleo->GetPointerToScriptVar(handle)->i = gDurationTicks;
    cleo->GetPointerToScriptVar(handle)->f = gScanRadius;
    cleo->GetPointerToScriptVar(handle)->i = gHudWidgetID;
}

static void TryInitCleoBridge()
{
    if (gOpcodeRegistered) return;
    cleo = (cleo_ifs_t*)GetInterface("CLEO");
    if (cleo)
    {
        cleo->RegisterOpcode(0x0D01, Opcode_GetDeadeyeConfig);
        gOpcodeRegistered = true;
        logger->Info("Deadeye 64-bit CLEO bridge registered (0x0D01).");
    }
}

ON_MOD_PRELOAD()
{
    logger->SetTag("Deadeye64");
}

ON_MOD_LOAD()
{
    LoadDeadeyeConfig();
    TryInitCleoBridge();
}

ON_ALL_MODS_LOAD()
{
    TryInitCleoBridge();
}
