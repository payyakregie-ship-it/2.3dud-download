#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>

using namespace geode::prelude;

// URCLAIM Icon Kit is editor UI only. It does not create custom level
// objects or write mod-specific data into a level, so the level remains
// made from ordinary Geometry Dash objects.
class $modify(URCLAIMLevelEditorLayer, LevelEditorLayer) {
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) {
            return false;
        }

        if (noUI) {
            return true;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto buttonSprite = ButtonSprite::create(
            "ICON KIT",
            70,
            0,
            0.6f,
            true,
            "goldFont.fnt",
            "GJ_button_01.png",
            30.0f
        );

        if (!buttonSprite) {
            log::warn("URCLAIM Icon Kit: could not create editor button sprite.");
            return true;
        }

        auto button = CCMenuItemSpriteExtra::create(
            buttonSprite,
            this,
            menu_selector(URCLAIMLevelEditorLayer::onURCLAIMIconKit)
        );

        auto menu = CCMenu::create();
        if (!button || !menu) {
            log::warn("URCLAIM Icon Kit: could not create editor menu.");
            return true;
        }

        menu->addChild(button);
        menu->setPosition({winSize.width - 55.0f, winSize.height - 65.0f});
        menu->setID("urclaim-icon-kit-menu");
        this->addChild(menu, 1000);

        return true;
    }

    void onURCLAIMIconKit(CCObject*) {
        FLAlertLayer::create(
            "URCLAIM ICON KIT",
            "EDITOR ICON SETTINGS\n\n"
            "This editor tool is a safe starting point for the Icon in Editor feature.\n\n"
            "The video reference shows an icon-selection grid and an OK button. "
            "The full selectable icon grid and live player preview still need "
            "to be connected to Geometry Dash's player-icon data.",
            "OK"
        )->show();
    }
};

$execute {
    log::info("URCLAIM Icon Kit loaded.");
}
