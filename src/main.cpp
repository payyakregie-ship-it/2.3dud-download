#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

namespace {
    constexpr int ICON_COUNT = 8;

    const char* iconNames[ICON_COUNT] = {
        "Cube", "Ship", "Ball", "UFO", "Wave", "Robot", "Spider", "Swing"
    };

    const ccColor3B palette[] = {
        {255, 70, 70}, {255, 170, 40}, {255, 235, 70},
        {90, 220, 100}, {60, 190, 255}, {100, 100, 255},
        {190, 90, 255}, {255, 100, 200}, {245, 245, 245},
        {35, 35, 35}
    };
    constexpr int PALETTE_COUNT = sizeof(palette) / sizeof(palette[0]);
}

class $modify(URCLAIMLevelEditorLayer, LevelEditorLayer) {
    int m_iconType = 0;
    int m_primary = 0;
    int m_secondary = 4;
    int m_glow = 6;

    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;
        if (noUI) return true;

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        if (!menu) return true;

        auto makeButton = [this, menu](char const* title, SEL_MenuHandler callback, float y) {
            auto sprite = ButtonSprite::create(title, 86, 0, 0.48f, true,
                "goldFont.fnt", "GJ_button_01.png", 25.0f);
            if (!sprite) return;
            auto item = CCMenuItemSpriteExtra::create(sprite, this, callback);
            if (item) {
                item->setPosition({0, y});
                menu->addChild(item);
            }
        };

        makeButton("ICON KIT", menu_selector(URCLAIMLevelEditorLayer::onOpenKit), 0);
        menu->setPosition({size.width - 62.0f, size.height - 65.0f});
        menu->setID("urclaim-icon-kit-menu");
        this->addChild(menu, 1000);
        return true;
    }

    void onOpenKit(CCObject*) {
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        if (!panel) return;
        panel->setID("urclaim-icon-kit-panel");
        panel->setPosition({size.width - 105.0f, size.height * 0.48f});
        this->addChild(panel, 1100);

        auto background = CCLayerColor::create({15, 15, 15, 235}, 205.0f, 245.0f);
        if (background) {
            background->setPosition({-102.5f, -122.5f});
            panel->addChild(background);
        }

        auto title = CCLabelBMFont::create("URCLAIM ICON KIT", "goldFont.fnt");
        if (title) {
            title->setScale(0.48f);
            title->setPosition({0, 105});
            panel->addChild(title);
        }

        auto preview = SimplePlayer::create(1);
        if (preview) {
            preview->setScale(1.25f);
            preview->setPosition({0, 52});
            panel->addChild(preview, 2, 20);
            refreshPreview(panel);
        }

        addPanelButton(panel, "TYPE -", menu_selector(URCLAIMLevelEditorLayer::onTypePrev), 12);
        addPanelButton(panel, "TYPE +", menu_selector(URCLAIMLevelEditorLayer::onTypeNext), -20);
        addPanelButton(panel, "PRIMARY COLOR", menu_selector(URCLAIMLevelEditorLayer::onPrimary), -52);
        addPanelButton(panel, "SECONDARY COLOR", menu_selector(URCLAIMLevelEditorLayer::onSecondary), -84);
        addPanelButton(panel, "GLOW COLOR", menu_selector(URCLAIMLevelEditorLayer::onGlow), -116);
        addPanelButton(panel, "CLOSE", menu_selector(URCLAIMLevelEditorLayer::onCloseKit), -148);
        updatePanelText(panel);
    }

    void addPanelButton(CCNode* panel, char const* text, SEL_MenuHandler callback, float y) {
        auto sprite = ButtonSprite::create(text, 150, 0, 0.42f, true,
            "goldFont.fnt", "GJ_button_01.png", 25.0f);
        if (!sprite) return;
        auto item = CCMenuItemSpriteExtra::create(sprite, this, callback);
        auto menu = CCMenu::create();
        if (!item || !menu) return;
        menu->addChild(item);
        menu->setPosition({0, y});
        panel->addChild(menu);
    }

    CCNode* getPanel() {
        return this->getChildByID("urclaim-icon-kit-panel");
    }

    void refreshPreview(CCNode* panel) {
        auto preview = typeinfo_cast<SimplePlayer*>(panel->getChildByTag(20));
        if (!preview) return;
        preview->updatePlayerFrame(1, static_cast<IconType>(m_iconType));
        preview->setColors(palette[m_primary], palette[m_secondary]);
        preview->enableCustomGlowColor(palette[m_glow]);
        preview->updateColors();
    }

    void updatePanelText(CCNode* panel) {
        auto label = CCLabelBMFont::create(
            fmt::format("{}  P:{} S:{} G:{}", iconNames[m_iconType],
                m_primary + 1, m_secondary + 1, m_glow + 1).c_str(),
            "bigFont.fnt");
        if (!label) return;
        label->setScale(0.30f);
        label->setPosition({0, 83});
        panel->addChild(label, 3, 21);
    }

    void refreshKit() {
        auto panel = getPanel();
        if (!panel) return;
        if (auto old = panel->getChildByTag(21)) old->removeFromParent();
        refreshPreview(panel);
        updatePanelText(panel);
    }

    void onTypePrev(CCObject*) {
        m_iconType = (m_iconType + ICON_COUNT - 1) % ICON_COUNT;
        refreshKit();
    }
    void onTypeNext(CCObject*) {
        m_iconType = (m_iconType + 1) % ICON_COUNT;
        refreshKit();
    }
    void onPrimary(CCObject*) {
        m_primary = (m_primary + 1) % PALETTE_COUNT;
        refreshKit();
    }
    void onSecondary(CCObject*) {
        m_secondary = (m_secondary + 1) % PALETTE_COUNT;
        refreshKit();
    }
    void onGlow(CCObject*) {
        m_glow = (m_glow + 1) % PALETTE_COUNT;
        refreshKit();
    }
    void onCloseKit(CCObject*) {
        if (auto panel = getPanel()) panel->removeFromParent();
    }
};

$execute {
    log::info("URCLAIM Icon Kit loaded.");
}
