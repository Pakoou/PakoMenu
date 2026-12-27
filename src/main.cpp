#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>
#include <Geode/modify/CCTransitionFade.hpp>
#include "Config.hpp"
#include "MenuPopup.hpp"

using namespace geode::prelude;

// Botón en el Menú Principal
class $modify(PakoMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        auto menu = this->getChildByID("bottom-menu");
        if (menu) {
            auto spr = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_optionsBtn_001.png", 1.f, CircleBaseColor::DarkPurple, CircleBaseSize::Medium
            );
            auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(PakoMenuLayer::onOpenPakoMenu));
            menu->addChild(btn);
            menu->updateLayout();
        }
        return true;
    }

    void onOpenPakoMenu(CCObject*) {
        PakoMenuPopup::create()->show();
    }
};

// Botón en el Menú de Pausa
class $modify(PakoPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto menu = this->getChildByID("left-button-menu");
        if (menu) {
            auto spr = CircleButtonSprite::createWithSpriteFrameName(
                "GJ_optionsBtn_001.png", 1.f, CircleBaseColor::DarkPurple, CircleBaseSize::Small
            );
            auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(PakoPauseLayer::onOpenPakoMenu));
            menu->addChild(btn);
            menu->updateLayout();
        }
    }

    void onOpenPakoMenu(CCObject*) {
        PakoMenuPopup::create()->show();
    }
};

// Abrir con la tecla TAB en cualquier pantalla
class $modify(PakoKeyboard, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool isKeyDown, bool isRepeat) {
        if (isKeyDown && !isRepeat && key == KEY_Tab) {
            PakoMenuPopup::create()->show();
            return true;
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, isKeyDown, isRepeat);
    }
};

// Hacks activos en PlayLayer (Noclip + Safe Mode)
class $modify(PakoPlayLayer, PlayLayer) {
    void destroyPlayer(PlayerObject* player, GameObject* object) {
        auto& cfg = PakoConfig::get();
        // Si Noclip está activo y no es el pincho anticheat de inicio
        if (cfg.noclip && object != m_anticheatSpike) {
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }

    void levelComplete() {
        auto& cfg = PakoConfig::get();
        bool blockSave = cfg.safeMode || (cfg.autoSafeMode && cfg.hasCheatsEnabled());
        if (blockSave) {
            this->onQuit();
            FLAlertLayer::create("Safe Mode", "Progreso bloqueado por seguridad.", "OK")->show();
            return;
        }
        PlayLayer::levelComplete();
    }
};

// No Transition
class $modify(PakoTransition, CCTransitionFade) {
    bool initWithDuration(float t, CCScene* scene, ccColor3B const& color) {
        if (PakoConfig::get().noTransition) {
            t = 0.0f;
        }
        return CCTransitionFade::initWithDuration(t, scene, color);
    }
};
