#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include "loader/ModCatalog.hpp"
using namespace geode::prelude;

namespace {
    constexpr float W = 300.f, H = 300.f;
    bool enabled(std::string_view id) {
        return Mod::get()->getSavedValue<bool>(std::string("enabled.") + std::string(id), false);
    }
    void saveEnabled(std::string_view id, bool value) {
        Mod::get()->setSavedValue<bool>(std::string("enabled.") + std::string(id), value);
    }
}

class $modify(LoaderMenuLayer, MenuLayer) {
    struct Fields { CCNode* panel = nullptr; };

    bool init() {
        if (!MenuLayer::init()) return false;
        auto win = CCDirector::sharedDirector()->getWinSize();
        auto sprite = ButtonSprite::create("2.3 LOADER", 100, 0, 0.55f, true,
            "goldFont.fnt", "GJ_button_01.png", 25.f);
        if (!sprite) return true;
        auto button = CCMenuItemSpriteExtra::create(sprite, this,
            menu_selector(LoaderMenuLayer::onOpenLoader));
        auto menu = CCMenu::create();
        if (button && menu) {
            menu->addChild(button);
            menu->setPosition({win.width - 72.f, win.height * 0.55f});
            this->addChild(menu, 1000);
        }
        return true;
    }

    void onOpenLoader(CCObject*) {
        if (m_fields->panel) { onCloseLoader(nullptr); return; }
        auto win = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        if (!panel) return;
        panel->setContentSize({W, H});
        panel->setPosition({win.width / 2.f - W / 2.f, win.height / 2.f - H / 2.f});
        this->addChild(panel, 2000);
        m_fields->panel = panel;

        auto bg = CCLayerColor::create({15, 15, 18, 245}, W, H);
        if (bg) panel->addChild(bg, -1);
        auto title = CCLabelBMFont::create("2.3 LOADER | MOD STORE", "goldFont.fnt");
        if (title) { title->setScale(0.48f); title->setPosition({W/2, H-22}); panel->addChild(title); }
        auto subtitle = CCLabelBMFont::create("GD 2.2081 - Android32 / Android64", "bigFont.fnt");
        if (subtitle) { subtitle->setScale(0.28f); subtitle->setPosition({W/2, H-43}); panel->addChild(subtitle); }

        float y = H - 76.f;
        for (std::size_t i = 0; i < loader23::kModCatalog.size(); ++i) {
            auto const& mod = loader23::kModCatalog[i];
            auto label = fmt::format("{} [{}]", mod.name, enabled(mod.id) ? "ON" : "OFF");
            auto sprite = ButtonSprite::create(label.c_str(), 220, 0, 0.34f, true,
                "goldFont.fnt", "GJ_button_01.png", 20.f);
            auto item = sprite ? CCMenuItemSpriteExtra::create(sprite, this,
                menu_selector(LoaderMenuLayer::onToggleMod)) : nullptr;
            auto menu = CCMenu::create();
            if (item && menu) {
                item->setTag(static_cast<int>(i));
                menu->addChild(item);
                menu->setPosition({W/2, y});
                panel->addChild(menu);
            }
            y -= 25.f;
        }
        auto note = CCLabelBMFont::create("Downloads require published, verified packages.", "bigFont.fnt");
        if (note) { note->setScale(0.235f); note->setPosition({W/2, 16}); panel->addChild(note); }
        auto closeSprite = ButtonSprite::create("CLOSE", 70, 0, 0.4f, true,
            "goldFont.fnt", "GJ_button_01.png", 20.f);
        auto close = closeSprite ? CCMenuItemSpriteExtra::create(closeSprite, this,
            menu_selector(LoaderMenuLayer::onCloseLoader)) : nullptr;
        auto closeMenu = CCMenu::create();
        if (close && closeMenu) {
            closeMenu->addChild(close);
            closeMenu->setPosition({W-43, H-20});
            panel->addChild(closeMenu);
        }
    }

    void onToggleMod(CCObject* sender) {
        auto item = typeinfo_cast<CCMenuItem*>(sender);
        if (!item) return;
        int index = item->getTag();
        if (index < 0 || index >= static_cast<int>(loader23::kModCatalog.size())) return;
        auto const& mod = loader23::kModCatalog[static_cast<std::size_t>(index)];
        saveEnabled(mod.id, !enabled(mod.id));
        onCloseLoader(nullptr);
        onOpenLoader(nullptr);
    }

    void onCloseLoader(CCObject*) {
        if (m_fields->panel) { m_fields->panel->removeFromParent(); m_fields->panel = nullptr; }
    }
};

$execute { log::info("2.3 Loader framework initialized."); }
