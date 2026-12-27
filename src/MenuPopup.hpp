#pragma once
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/TextInput.hpp>
#include "Config.hpp"
#include <vector>
#include <algorithm>

using namespace geode::prelude;

struct HackItem {
    std::string name;
    std::string desc;
    int category;
    bool* togglePtr;
};

class PakoMenuPopup : public geode::Popup<> {
protected:
    CCNode* m_contentArea = nullptr;
    TextInput* m_searchInput = nullptr;
    std::vector<HackItem> m_allHacks;

    bool setup() override {
        this->setTitle("PakoMenu v1.0");
        auto winSize = m_mainLayer->getContentSize();
        auto& cfg = PakoConfig::get();

        // Registramos las funciones por categoría
        m_allHacks = {
            // 0: Práctica
            {"StartPos Switcher", "Cambia entre StartPos con Q/E o flechas.", 0, &cfg.startPosSwitcher},
            {"Show Hitboxes", "Muestra las hitboxes reales del nivel.", 0, &cfg.showHitboxes},
            {"Hitboxes On Death", "Muestra hitboxes solo al morir.", 0, &cfg.hitboxesOnDeath},
            {"Practice Music Hack", "Usa la musica original en modo practica.", 0, &cfg.practiceMusicHack},
            {"Smart StartPos", "Detecta gravedad, velocidad y modo en StartPos.", 0, &cfg.smartStartPos},

            // 1: Física & FPS
            {"TPS Bypass (240)", "Fuerza la fisica a 240 ticks por segundo.", 1, &cfg.tpsBypass},
            {"FPS Unlocker", "Desbloquea el limite de fotogramas.", 1, &cfg.fpsUnlocker},
            {"Click Between Frames", "Registra clics entre fotogramas (CBF).", 1, &cfg.cbf},
            {"No Transition", "Elimina las transiciones entre pantallas.", 1, &cfg.noTransition},

            // 2: Jugador
            {"Safe Mode", "Evita guardar progreso o stats del nivel.", 2, &cfg.safeMode},
            {"Auto Safe Mode", "Activa Safe Mode si usas hacks ilegales.", 2, &cfg.autoSafeMode},
            {"Noclip", "Te hace inmortal ante obstaculos y pinchos.", 2, &cfg.noclip},
            {"Noclip Accuracy", "Muestra tu precision real usando Noclip.", 2, &cfg.noclipAccuracy},
            {"Jump Hack", "Permite saltar infinitamente en el aire.", 2, &cfg.jumpHack},
            {"No Solid", "Desactiva colision con bloques normales.", 2, &cfg.noSolid},

            // 3: Visual & Anti-Lag
            {"Icon Hack", "Desbloquea todos los iconos y colores.", 3, &cfg.iconHack},
            {"No Particles", "Elimina particulas para ganar FPS.", 3, &cfg.noParticles},
            {"No Glow", "Quita el brillo excesivo de los objetos.", 3, &cfg.noGlow},
            {"Solid Wave Trail", "Hace solida la estela del Wave.", 3, &cfg.solidWaveTrail},
            {"No Trail", "Oculta la estela detras del jugador.", 3, &cfg.noTrail},
            {"Disable Shake", "Bloquea triggers de vibracion de camara.", 3, &cfg.disableShake},
            {"No Flash", "Elimina destellos blancos de pantalla.", 3, &cfg.noFlash},
            {"Force LDM", "Activa Low Detail Mode automaticamente.", 3, &cfg.forceLDM},

            // 4: Editor & Niveles
            {"Copy Hack", "Permite copiar cualquier nivel online.", 4, &cfg.copyHack},
            {"Verify Hack", "Sube niveles sin necesidad de verificarlos.", 4, &cfg.verifyHack},
            {"Object Limit Bypass", "Elimina el limite de objetos en el editor.", 4, &cfg.objectLimitBypass},
            {"Zoom / Pan Bypass", "Desbloquea el zoom libre en el editor.", 4, &cfg.zoomPanBypass},
            {"Free Scroll", "Mueve la camara fuera de los bordes.", 4, &cfg.freeScroll},

            // 5: HUD & Showcases
            {"Cheat Indicator", "Punto verde/rojo segun legalidad.", 5, &cfg.cheatIndicator},
            {"CPS Counter", "Muestra tus clics por segundo.", 5, &cfg.cpsCounter},
            {"Attempts & Best Run", "Muestra mejor porcentaje desde StartPos.", 5, &cfg.bestRun},
            {"Hide UI", "Oculta barra, pausa y textos para grabar.", 5, &cfg.hideUI},
            {"Auto-Retry", "Reinicia instantaneamente al morir.", 5, &cfg.autoRetry},
            {"No Death Effect", "Quita la explosion al morir.", 5, &cfg.noDeathEffect}
        };

        // Barra de búsqueda arriba
        m_searchInput = TextInput::create(260.f, "Buscar funcion...", "bigFont.fnt");
        m_searchInput->setScale(0.6f);
        m_searchInput->setPosition({winSize.width / 2 + 45.f, winSize.height - 42.f});
        m_searchInput->setCallback([this](const std::string& text) {
            PakoConfig::get().searchQuery = text;
            this->refreshContent();
        });
        m_mainLayer->addChild(m_searchInput);

        // Barra lateral de categorías (Estilo QOLMod)
        std::vector<std::string> categories = {
            "Practica", "Fisica", "Jugador", "Visual", "Editor", "HUD/UI"
        };

        auto sidebarMenu = CCMenu::create();
        sidebarMenu->setPosition({65.f, winSize.height / 2 - 10.f});
        m_mainLayer->addChild(sidebarMenu);

        for (int i = 0; i < categories.size(); i++) {
            auto spr = ButtonSprite::create(categories[i].c_str(), 85, true, "bigFont.fnt", "GJ_button_04.png", 24.f, 0.45f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(PakoMenuPopup::onSelectTab));
            btn->setTag(i);
            btn->setPosition({0.f, 85.f - (i * 32.f)});
            sidebarMenu->addChild(btn);
        }

        // Área derecha para las opciones
        m_contentArea = CCNode::create();
        m_contentArea->setPosition({130.f, 20.f});
        m_mainLayer->addChild(m_contentArea);

        this->refreshContent();
        return true;
    }

    void onSelectTab(CCObject* sender) {
        PakoConfig::get().currentTab = sender->getTag();
        PakoConfig::get().searchQuery = "";
        m_searchInput->setString("");
        this->refreshContent();
    }

    void refreshContent() {
        m_contentArea->removeAllChildren();
        auto& cfg = PakoConfig::get();

        auto menu = CCMenu::create();
        menu->setPosition({0.f, 0.f});
        m_contentArea->addChild(menu);

        std::string query = cfg.searchQuery;
        std::transform(query.begin(), query.end(), query.begin(), ::tolower);

        int count = 0;
        for (size_t i = 0; i < m_allHacks.size(); i++) {
            auto& hack = m_allHacks[i];

            if (!query.empty()) {
                std::string lowerName = hack.name;
                std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);
                if (lowerName.find(query) == std::string::npos) continue;
            } else {
                if (hack.category != cfg.currentTab) continue;
            }

            if (count >= 7) break; // Caben 7 por página limpiamente

            float yPos = 215.f - (count * 32.f);

            // Checkbox estilo GD
            auto toggle = CCMenuItemToggler::createWithStandardSprites(
                this, menu_selector(PakoMenuPopup::onToggleHack), 0.65f
            );
            toggle->toggle(*hack.togglePtr);
            toggle->setTag(static_cast<int>(i));
            toggle->setPosition({15.f, yPos});
            menu->addChild(toggle);

            // Nombre del hack
            auto label = CCLabelBMFont::create(hack.name.c_str(), "bigFont.fnt");
            label->setScale(0.42f);
            label->setAnchorPoint({0.f, 0.5f});
            label->setPosition({35.f, yPos + 5.f});
            m_contentArea->addChild(label);

            // Descripción pequeña debajo
            auto desc = CCLabelBMFont::create(hack.desc.c_str(), "chatFont.fnt");
            desc->setScale(0.55f);
            desc->setColor({180, 180, 180});
            desc->setAnchorPoint({0.f, 0.5f});
            desc->setPosition({35.f, yPos - 7.f});
            m_contentArea->addChild(desc);

            count++;
        }
    }

    void onToggleHack(CCObject* sender) {
        auto toggle = static_cast<CCMenuItemToggler*>(sender);
        int idx = toggle->getTag();
        *m_allHacks[idx].togglePtr = !toggle->isToggled();
    }

public:
    static PakoMenuPopup* create() {
        auto ret = new PakoMenuPopup();
        if (ret->initAnchored(440.f, 290.f, "GJ_square02.png")) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};
