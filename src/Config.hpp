#pragma once
#include <string>

struct PakoConfig {
    // Práctica
    bool startPosSwitcher = false;
    bool showHitboxes = false;
    bool hitboxesOnDeath = false;
    bool practiceMusicHack = false;
    float speedhack = 1.0f;
    bool smartStartPos = false;

    // Física & FPS
    bool tpsBypass = false;
    float tpsValue = 240.0f;
    bool fpsUnlocker = false;
    float fpsValue = 240.0f;
    bool cbf = false;
    bool noTransition = false;

    // Jugador (Cheats)
    bool safeMode = true;
    bool autoSafeMode = true;
    bool noclip = false;
    bool noclipAccuracy = false;
    bool jumpHack = false;
    bool noSolid = false;

    // Visual & Anti-Lag
    bool iconHack = false;
    bool noParticles = false;
    bool noGlow = false;
    bool solidWaveTrail = false;
    bool noTrail = false;
    bool disableShake = false;
    bool noFlash = false;
    bool forceLDM = false;

    // Editor
    bool objectLimitBypass = false;
    bool customObjectBypass = false;
    bool zoomPanBypass = false;
    bool freeScroll = false;
    bool verifyHack = false;
    bool copyHack = false;

    // HUD & Labels
    bool cheatIndicator = true;
    bool cpsCounter = false;
    bool bestRun = false;
    bool clockLabel = false;

    // Audio & Showcases
    bool musicUnlocker = false;
    bool pitchShifter = false;
    bool hideUI = false;
    bool autoRetry = false;
    bool noDeathEffect = false;

    // Estado interno del menú
    int currentTab = 0;
    std::string searchQuery = "";

    static PakoConfig& get() {
        static PakoConfig instance;
        return instance;
    }

    bool hasCheatsEnabled() const {
        return noclip || jumpHack || noSolid || speedhack != 1.0f || cbf;
    }
};
