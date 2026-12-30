#include "ModMenuPopup.hpp"
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <ctime>
#include <deque>

using namespace geode::prelude;

namespace {
    // Live session & gameplay tracking
    std::deque<double> g_recentClicks;
    int g_totalClicks = 0;
    int g_noclipFrames = 0;
    int g_noclipSafeFrames = 0;
    float g_attemptElapsed = 0.f;
    float g_colorHue = 0.f;

    double nowSeconds() {
        return static_cast<double>(clock()) / CLOCKS_PER_SEC;
    }

    void recordClick() {
        double t = nowSeconds();
        g_recentClicks.push_back(t);
        g_totalClicks++;
        while (!g_recentClicks.empty() && (t - g_recentClicks.front()) > 1.0) {
            g_recentClicks.pop_front();
        }
    }

    int getCurrentCPS() {
        double t = nowSeconds();
        while (!g_recentClicks.empty() && (t - g_recentClicks.front()) > 1.0) {
            g_recentClicks.pop_front();
        }
        return static_cast<int>(g_recentClicks.size());
    }

    ccColor3B hsvToRgb(float h, float s, float v) {
        float c = v * s;
        float x = c * (1.f - std::fabs(std::fmod(h / 60.f, 2.f) - 1.f));
        float m = v - c;
        float r = 0, g = 0, b = 0;
        if (h < 60)      { r = c; g = x; }
        else if (h < 120){ r = x; g = c; }
        else if (h < 180){ g = c; b = x; }
        else if (h < 240){ g = x; b = c; }
        else if (h < 300){ r = x; b = c; }
        else             { r = c; b = x; }
        return {
            static_cast<GLubyte>((r + m) * 255),
            static_cast<GLubyte>((g + m) * 255),
            static_cast<GLubyte>((b + m) * 255)
        };
    }

    void attachFloatingButton(CCLayer* parent) {
        if (parent->getChildByID("friend-qol-floating-menu")) return;

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setID("friend-qol-floating-menu");
        menu->setPosition({ 0, 0 });
        menu->setZOrder(999);

        auto spr = CircleButtonSprite::createWithSpriteFrameName(
            "GJ_infoIcon_001.png",
            1.f,
            CircleBaseColor::Green,
            CircleBaseSize::Small
        );
        spr->setScale(0.82f);

        auto btn = CCMenuItemExt::createSpriteExtra(spr, [](CCMenuItemSpriteExtra*) {
            FriendModMenu::create()->show();
        });

        float savedX = Mod::get()->getSavedValue<float>("ui.btn_x", 28.f);
        float savedY = Mod::get()->getSavedValue<float>("ui.btn_y", winSize.height - 28.f);
        btn->setPosition({ savedX, savedY });
        menu->addChild(btn);
        parent->addChild(menu);
    }
}

class $modify(FriendMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        attachFloatingButton(this);

        if (isFeatureEnabled("vis.friend_badge")) {
            auto winSize = CCDirector::get()->getWinSize();
            auto badge = CCLabelBMFont::create("SQUAD MOD ACTIVE", "goldFont.fnt");
            badge->setScale(0.5f);
            badge->setPosition({ winSize.width / 2, winSize.height - 22.f });
            this->addChild(badge, 999);
        }
        return true;
    }
};

class $modify(FriendPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        attachFloatingButton(this);
        g_attemptElapsed = 0.f;
        g_noclipFrames = 0;
        g_noclipSafeFrames = 0;

        auto winSize = CCDirector::get()->getWinSize();
        auto hud = CCLabelBMFont::create("", "chatFont.fnt");
        hud->setID("friend-qol-hud");
        hud->setScale(0.62f);
        hud->setAnchorPoint({ 1.f, 1.f });
        hud->setPosition({ winSize.width - 12.f, winSize.height - 12.f });
        this->addChild(hud, 999);

        if (isFeatureEnabled("cheat.safe_mode")) {
            auto safe = CCLabelBMFont::create("SAFE MODE", "bigFont.fnt");
            safe->setScale(0.38f);
            safe->setColor({ 255, 220, 90 });
            safe->setPosition({ 72.f, winSize.height - 28.f });
            this->addChild(safe, 999);
        }

        return true;
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        g_attemptElapsed = 0.f;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        g_attemptElapsed += dt;

        // Cycle icon colors if Rainbow or Pastel is active
        bool rainbow = isFeatureEnabled("vis.rainbow_icons");
        bool pastel = isFeatureEnabled("vis.pastel_icons");
        if (rainbow || pastel) {
            g_colorHue = std::fmod(g_colorHue + dt * 90.f, 360.f);
            float sat = pastel ? 0.45f : 1.f;
            float val = pastel ? 0.98f : 1.f;
            auto col = hsvToRgb(g_colorHue, sat, val);
            if (m_player1) {
                m_player1->setColor(col);
            }
        }

        // Update HUD readout
        if (auto hud = static_cast<CCLabelBMFont*>(this->getChildByID("friend-qol-hud"))) {
            std::string lines;
            if (isFeatureEnabled("hud.cps_counter")) {
                lines += fmt::format("CPS: {} (Total: {})\n", getCurrentCPS(), g_totalClicks);
            }
            if (isFeatureEnabled("hud.fps_counter") && dt > 0.f) {
                int fps = static_cast<int>(1.f / dt);
                float ms = dt * 1000.f;
                lines += fmt::format("FPS: {} ({:.1f} ms)\n", fps, ms);
            }
            if (isFeatureEnabled("hud.attempt_info")) {
                lines += fmt::format("Time: {:.2f}s\n", g_attemptElapsed);
            }
            if (isFeatureEnabled("hud.noclip_accuracy") && g_noclipFrames > 0) {
                float acc = (static_cast<float>(g_noclipSafeFrames) / g_noclipFrames) * 100.f;
                lines += fmt::format("Noclip Acc: {:.2f}%\n", acc);
            }
            if (isFeatureEnabled("hud.jumps_and_clock")) {
                std::time_t now = std::time(nullptr);
                std::tm localTm{};
#if defined(_WIN32)
                localtime_s(&localTm, &now);
#else
                localtime_r(&now, &localTm);
#endif
                lines += fmt::format("Clock: {:02d}:{:02d}:{:02d}\n", localTm.tm_hour, localTm.tm_min, localTm.tm_sec);
            }
            hud->setString(lines.c_str());
        }
    }

    void destroyPlayer(PlayerObject* player, GameObject* object) {
        if (isFeatureEnabled("cheat.noclip")) {
            g_noclipFrames++;
            return;
        }
        PlayLayer::destroyPlayer(player, object);
    }
};

class $modify(FriendPlayerObject, PlayerObject) {
    bool pushButton(PlayerButton btn) {
        recordClick();
        return PlayerObject::pushButton(btn);
    }
};
