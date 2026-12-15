#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <hiimjustin000.more_icons/include/MoreIcons.hpp>

using namespace geode::prelude;

namespace {
    constexpr int ICON_COUNT = 8;
    constexpr int MAX_ICON_ID = 500;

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
    int m_iconID = 1;
    int m_primary = 0;
    int m_secondary = 4;
    int m_glow = 6;
    std::vector<IconInfo*> m_packIcons;
    int m_packIconIndex = 0;
    bool m_usingPackIcon = false;

    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;
        if (noUI) return true;

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto menu = CCMenu::create();
        if (!menu) return true;

        auto sprite = ButtonSprite::create("ICON KIT", 86, 0, 0.48f, true,
            "goldFont.fnt", "GJ_button_01.png", 25.0f);
        if (sprite) {
            auto item = CCMenuItemSpriteExtra::create(
                sprite, this, menu_selector(URCLAIMLevelEditorLayer::onOpenKit));
            if (item) menu->addChild(item);
        }

        menu->setPosition({size.width - 62.0f, size.height - 65.0f});
        menu->setID("urclaim-icon-kit-menu");
        this->addChild(menu, 1000);
        return true;
    }

    void onOpenKit(CCObject*) {
        if (getPanel()) return;

        refreshPackIcons();
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        if (!panel) return;
        panel->setID("urclaim-icon-kit-panel");
        panel->setPosition({size.width - 112.0f, size.height * 0.48f});
        this->addChild(panel, 1100);

        auto background = CCLayerColor::create({15, 15, 15, 235}, 240.0f, 350.0f);
        if (background) {
            background->setPosition({-120.0f, -175.0f});
            panel->addChild(background);
        }

        auto title = CCLabelBMFont::create("URCLAIM ICON KIT", "goldFont.fnt");
        if (title) {
            title->setScale(0.48f);
            title->setPosition({0, 155});
            panel->addChild(title);
        }

        auto preview = SimplePlayer::create(m_iconID);
        if (preview) {
            preview->setScale(1.15f);
            preview->setPosition({0, 120});
            panel->addChild(preview, 2, 20);
            refreshPreview(panel);
        }

        addPanelButton(panel, "TYPE -", menu_selector(URCLAIMLevelEditorLayer::onTypePrev), 42);
        addPanelButton(panel, "TYPE +", menu_selector(URCLAIMLevelEditorLayer::onTypeNext), 12);
        addPanelButton(panel, "ICON -", menu_selector(URCLAIMLevelEditorLayer::onIconPrev), -18);
        addPanelButton(panel, "ICON +", menu_selector(URCLAIMLevelEditorLayer::onIconNext), -48);
        addPanelButton(panel, "PRIMARY COLOR", menu_selector(URCLAIMLevelEditorLayer::onPrimary), -78);
        addPanelButton(panel, "SECONDARY COLOR", menu_selector(URCLAIMLevelEditorLayer::onSecondary), -108);
        addPanelButton(panel, "GLOW COLOR", menu_selector(URCLAIMLevelEditorLayer::onGlow), -138);
        addPanelButton(panel, "CLOSE", menu_selector(URCLAIMLevelEditorLayer::onCloseKit), -168);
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
        preview->updatePlayerFrame(m_iconID, static_cast<IconType>(m_iconType));
        preview->setColors(palette[m_primary], palette[m_secondary]);
        preview->enableCustomGlowColor(palette[m_glow]);
        preview->updateColors();
    }

    void updatePanelText(CCNode* panel) {
        auto label = CCLabelBMFont::create(
            fmt::format("{}  ID:{}  P:{} S:{} G:{}", iconNames[m_iconType],
                m_iconID, m_primary + 1, m_secondary + 1, m_glow + 1).c_str(),
            "bigFont.fnt");
        if (!label) return;
        label->setScale(0.27f);
        label->setPosition({0, 88});
        panel->addChild(label, 3, 21);
    }

    void refreshPackIcons() {\n        m_packIcons.clear();\n        m_packIconIndex = 0;\n        if (!MoreIcons::loaded()) return;\n        for (auto icon : MoreIcons::getIcons(static_cast<IconType>(m_iconType))) {\n            if (icon && !icon->packID.empty()) m_packIcons.push_back(icon);\n        }\n    }\n\n    void refreshKit() {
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
    void onIconPrev(CCObject*) {
        m_usingPackIcon = false;
        m_iconID = m_iconID <= 1 ? MAX_ICON_ID : m_iconID - 1;
        refreshKit();
    }
    void onIconNext(CCObject*) {
        m_usingPackIcon = false;
        m_iconID = m_iconID >= MAX_ICON_ID ? 1 : m_iconID + 1;
        refreshKit();
    }
    void onPackPrev(CCObject*) {\n        refreshPackIcons();\n        m_usingPackIcon = true;\n        if (!m_packIcons.empty()) m_packIconIndex = (m_packIconIndex + static_cast<int>(m_packIcons.size()) - 1) % static_cast<int>(m_packIcons.size());\n        refreshKit();\n    }\n    void onPackNext(CCObject*) {\n        refreshPackIcons();\n        m_usingPackIcon = true;\n        if (!m_packIcons.empty()) m_packIconIndex = (m_packIconIndex + 1) % static_cast<int>(m_packIcons.size());\n        refreshKit();\n    }\n    void onPrimary(CCObject*) {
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
