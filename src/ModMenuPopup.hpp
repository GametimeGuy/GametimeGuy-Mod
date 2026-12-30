#pragma once
#include "ModFeatures.hpp"
#include <Geode/ui/Popup.hpp>
#include <Geode/ui/ScrollLayer.hpp>

class FriendModMenu : public geode::Popup<> {
private:
    std::string m_currentTab = "Essential QOL";
    std::string m_searchQuery = "";
    ScrollLayer* m_scrollLayer = nullptr;
    CCLabelBMFont* m_tabTitle = nullptr;

    const std::vector<std::string> m_tabs = {
        "Essential QOL",
        "Info Labels",
        "Cheats & Bypasses",
        "Icon & Visuals",
        "Fun & Audio",
        "UI & Menu Engine"
    };

protected:
    bool setup() override {
        this->setTitle("Friend QOL Mod Menu");
        auto size = m_mainLayer->getContentSize();

        if (isFeatureEnabled("ui.remember_tab")) {
            m_currentTab = Mod::get()->getSavedValue<std::string>("ui.last_tab", "Essential QOL");
        }

        // Top tab bar
        auto tabMenu = CCMenu::create();
        tabMenu->setPosition({ 0, 0 });
        m_mainLayer->addChild(tabMenu);

        float tabWidth = (size.width - 24.f) / m_tabs.size();
        for (size_t i = 0; i < m_tabs.size(); ++i) {
            std::string tabName = m_tabs[i];
            std::string shortLabel = tabName.substr(0, 7);

            auto spr = ButtonSprite::create(shortLabel.c_str(), "goldFont.fnt", "GJ_button_01.png", 0.55f);
            spr->setScale(0.72f);

            auto btn = CCMenuItemExt::createSpriteExtra(spr, [this, tabName](CCMenuItemSpriteExtra*) {
                this->selectTab(tabName);
            });
            btn->setPosition({ 12.f + tabWidth * (i + 0.5f), size.height - 42.f });
            tabMenu->addChild(btn);
        }

        // Preset & Filter row
        auto utilMenu = CCMenu::create();
        utilMenu->setPosition({ 0, 0 });
        m_mainLayer->addChild(utilMenu);

        auto addPresetBtn = [&](const char* text, float x, auto fn) {
            auto spr = ButtonSprite::create(text, "bigFont.fnt", "GJ_button_04.png", 0.5f);
            spr->setScale(0.6f);
            auto b = CCMenuItemExt::createSpriteExtra(spr, [this, fn](CCMenuItemSpriteExtra*) {
                fn();
                this->rebuildList();
            });
            b->setPosition({ x, size.height - 68.f });
            utilMenu->addChild(b);
        };

        addPresetBtn("Legit", 42.f, [this]() { applyPreset("legit"); });
        addPresetBtn("Practice", 98.f, [this]() { applyPreset("practice"); });
        addPresetBtn("Chaos", 156.f, [this]() { applyPreset("chaos"); });
        addPresetBtn("Reset", 210.f, [this]() { applyPreset("reset"); });

        m_tabTitle = CCLabelBMFont::create(m_currentTab.c_str(), "bigFont.fnt");
        m_tabTitle->setScale(0.45f);
        m_tabTitle->setAnchorPoint({ 1.f, 0.5f });
        m_tabTitle->setPosition({ size.width - 14.f, size.height - 68.f });
        m_mainLayer->addChild(m_tabTitle);

        // Scrollable list area
        float listW = size.width - 24.f;
        float listH = size.height - 92.f;
        m_scrollLayer = ScrollLayer::create({ listW, listH });
        m_scrollLayer->setPosition({ 12.f, 12.f });
        m_mainLayer->addChild(m_scrollLayer);

        rebuildList();
        return true;
    }

    void selectTab(const std::string& tabName) {
        m_currentTab = tabName;
        Mod::get()->setSavedValue<std::string>("ui.last_tab", tabName);
        if (m_tabTitle) {
            m_tabTitle->setString(tabName.c_str());
        }
        rebuildList();
    }

    void applyPreset(const std::string& preset) {
        if (preset == "reset") {
            for (const auto& f : getAllFeatures()) {
                setFeatureEnabled(f.id, f.defaultVal);
            }
            return;
        }
        if (preset == "legit") {
            setFeatureEnabled("qol.startpos_switcher", true);
            setFeatureEnabled("qol.smart_practice_sync", true);
            setFeatureEnabled("qol.confirm_exit_restart", true);
            setFeatureEnabled("hud.cps_counter", true);
            setFeatureEnabled("hud.fps_counter", true);
            setFeatureEnabled("cheat.noclip", false);
        } else if (preset == "practice") {
            setFeatureEnabled("qol.startpos_switcher", true);
            setFeatureEnabled("qol.smart_practice_sync", true);
            setFeatureEnabled("qol.auto_checkpoint", true);
            setFeatureEnabled("cheat.noclip", true);
            setFeatureEnabled("hud.noclip_accuracy", true);
            setFeatureEnabled("cheat.hitbox_viewer", true);
        } else if (preset == "chaos") {
            setFeatureEnabled("vis.rainbow_icons", true);
            setFeatureEnabled("fun.camera_chaos", true);
            setFeatureEnabled("fun.random_zoom_pulse", true);
            setFeatureEnabled("fun.crash_hitstop", true);
        }
    }

    void rebuildList() {
        auto content = m_scrollLayer->m_contentLayer;
        content->removeAllChildren();

        std::vector<FeatureDef> matching;
        for (const auto& f : getAllFeatures()) {
            if (f.tab == m_currentTab) {
                matching.push_back(f);
            }
        }

        float rowHeight = isFeatureEnabled("ui.compact_rows") ? 24.f : 30.f;
        float totalHeight = std::max(m_scrollLayer->getContentSize().height, matching.size() * rowHeight + 10.f);
        content->setContentSize({ m_scrollLayer->getContentSize().width, totalHeight });

        auto menu = CCMenu::create();
        menu->setPosition({ 0, 0 });
        content->addChild(menu);

        for (size_t i = 0; i < matching.size(); ++i) {
            const auto& feat = matching[i];
            float y = totalHeight - (i + 0.5f) * rowHeight - 4.f;
            bool enabled = isFeatureEnabled(feat.id);

            auto toggler = CCMenuItemExt::createTogglerWithStandardSprites(
                0.68f,
                [feat](CCMenuItemToggler* sender) {
                    // sender->isToggled() reflects state prior to toggle flip in GD callbacks
                    setFeatureEnabled(feat.id, !sender->isToggled());
                }
            );
            toggler->toggle(enabled);
            toggler->setPosition({ 18.f, y });
            menu->addChild(toggler);

            std::string labelText = isFeatureEnabled("ui.show_ids")
                ? fmt::format("{} [{}]", feat.name, feat.id)
                : feat.name;

            auto lbl = CCLabelBMFont::create(labelText.c_str(), "bigFont.fnt");
            lbl->setScale(0.38f);
            lbl->setAnchorPoint({ 0.f, 0.5f });
            lbl->setPosition({ 38.f, y });
            content->addChild(lbl);
        }

        m_scrollLayer->moveToTop();
    }

public:
    static FriendModMenu* create() {
        auto ret = new FriendModMenu();
        if (ret->initAnchored(420.f, 270.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};
