#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#define MORE_ICONS_EVENTS
#include <hiimjustin000.more_icons/include/MoreIcons.hpp>
#include <algorithm>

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


class URCLAIMDraggableTab : public CCLayer {
public:
    std::function<void()> m_onTap;
    bool m_dragged = false;
    CCPoint m_lastTouch = CCPointZero;
    CCPoint m_startTouch = CCPointZero;

    static URCLAIMDraggableTab* create(std::function<void()> callback, char const* label = "ICON KIT") {
        auto ret = new URCLAIMDraggableTab();
        if (ret && ret->initWithCallback(std::move(callback), label)) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool initWithCallback(std::function<void()> callback, char const* label) {
        if (!CCLayer::init()) return false;
        m_onTap = std::move(callback);
        bool roundButton = std::string(label) == "F";
        this->setContentSize(roundButton ? CCSize{42.f, 42.f} : CCSize{112.f, 38.f});
        this->setTouchEnabled(true);
        auto bg = ButtonSprite::create(label, roundButton ? 42 : 100, 0,
            roundButton ? 0.58f : 0.48f, true, "goldFont.fnt",
            roundButton ? "GJ_button_02.png" : "GJ_button_01.png", 25.f);
        if (bg) {
            bg->setPosition(roundButton ? CCPoint{21.f, 21.f} : CCPoint{56.f, 19.f});
            this->addChild(bg);
        }
        return true;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        auto p = this->convertToNodeSpace(touch->getLocation());
        auto content = this->getContentSize();
        if (!CCRect(0.f, 0.f, content.width, content.height).containsPoint(p)) return false;
        m_dragged = false;
        m_lastTouch = touch->getLocation();
        m_startTouch = m_lastTouch;
        return true;
    }

    void ccTouchMoved(CCTouch* touch, CCEvent* event) override {
        auto now = touch->getLocation();
        auto delta = ccpSub(now, m_lastTouch);
        if (ccpDistance(now, m_startTouch) > 7.f) m_dragged = true;
        if (m_dragged) {
            auto pos = ccpAdd(this->getPosition(), delta);
            auto win = CCDirector::sharedDirector()->getWinSize();
            pos.x = std::max(56.f, std::min(win.width - 56.f, pos.x));
            pos.y = std::max(19.f, std::min(win.height - 19.f, pos.y));
            this->setPosition(pos);
        }
        m_lastTouch = now;
    }

    void ccTouchEnded(CCTouch* touch, CCEvent* event) override {
        if (!m_dragged && m_onTap) m_onTap();
    }
};

class $modify(URCLAIMLevelEditorLayer, LevelEditorLayer) {
    struct Fields {
        int m_iconType = 0;
        int m_iconID = 1;
        int m_primary = 0;
        int m_secondary = 4;
        int m_glow = 6;
        std::vector<IconInfo*> m_packIcons;
        std::vector<std::string> m_packIDs;
        std::vector<std::string> m_packNames;
        int m_packIndex = 0;
        int m_packIconIndex = 0;
        bool m_usingPackIcon = false;
        bool m_codeUnlocked = false;
        std::set<int> m_enabledFeatures;
    };
    bool init(GJGameLevel* level, bool noUI) {
        if (!LevelEditorLayer::init(level, noUI)) return false;
        if (noUI) return true;
        this->setKeyboardEnabled(true);

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto tab = URCLAIMDraggableTab::create([this]() { this->onOpenKit(nullptr); });
        if (tab) {
            tab->setID("urclaim-icon-kit-floating-tab");
            tab->setPosition({size.width - 70.f, size.height * 0.5f});
            this->addChild(tab, 2000);
        }
        auto dudTab = URCLAIMDraggableTab::create([this]() { this->onOpenDUD(nullptr); }, "2.3 DUD");
        if (dudTab) {
            dudTab->setID("dud-free-floating-tab");
            dudTab->setPosition({size.width - 70.f, size.height * 0.5f - 48.f});
            this->addChild(dudTab, 2000);
        }
        // Round R access button on the right. Use a native menu item so
        // Geometry Dash handles taps/clicks reliably on Android and Windows.
        auto rSprite = ButtonSprite::create("R", 42, 0, 0.58f, true,
            "goldFont.fnt", "GJ_button_02.png", 25.f);
        if (rSprite) {
            auto rButton = CCMenuItemSpriteExtra::create(rSprite, this,
                menu_selector(URCLAIMLevelEditorLayer::onRButton));
            auto rMenu = CCMenu::create();
            if (rButton && rMenu) {
                rButton->setID("dud-r-circle-button");
                rMenu->addChild(rButton);
                rMenu->setPosition({size.width - 30.f, size.height * 0.5f + 48.f});
                rMenu->setID("dud-r-circle-menu");
                this->addChild(rMenu, 5000);
            }
        }
        return true;
    }

    void onRButton(CCObject*) {
        if (m_fields->m_codeUnlocked) onOpenDUD(nullptr);
        else onOpenCodeGate(nullptr);
    }

    void keyDown(enumKeyCodes key, double timestamp) override {
        if (key == enumKeyCodes::KEY_A) {
            if (m_fields->m_codeUnlocked) onOpenDUD(nullptr);
            else onOpenCodeGate(nullptr);
            return;
        }
        if (key == enumKeyCodes::KEY_B) {
            onDUDClose(nullptr);
            onCloseCodeGate(nullptr);
            return;
        }
        LevelEditorLayer::keyDown(key, timestamp);
    }

    void onOpenCodeGate(CCObject*) {
        if (this->getChildByID("dud-code-panel")) return;
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        if (!panel) return;
        panel->setID("dud-code-panel");
        panel->setPosition({size.width * 0.5f, size.height * 0.5f});
        this->addChild(panel, 3600);
        auto bg = CCLayerColor::create({15, 15, 20, 250}, 300.f, 190.f);
        if (bg) { bg->setPosition({-150.f, -95.f}); panel->addChild(bg); }
        auto title = CCLabelBMFont::create("2.3 DUD ACCESS", "goldFont.fnt");
        if (title) { title->setPosition({0, 68.f}); title->setScale(0.55f); panel->addChild(title); }
        auto input = geode::TextInput::create(220.f, "Enter access code", "bigFont.fnt");
        if (input) {
            input->setID("dud-access-code-input");
            input->setPosition({0, 22.f});
            panel->addChild(input);
        }
        auto submitSprite = ButtonSprite::create("UNLOCK", 100, 0, 0.48f, true, "goldFont.fnt", "GJ_button_01.png", 25.f);
        auto submit = CCMenuItemSpriteExtra::create(submitSprite, this,
            menu_selector(URCLAIMLevelEditorLayer::onSubmitDUDCode));
        auto closeSprite = ButtonSprite::create("CLOSE", 100, 0, 0.48f, true, "goldFont.fnt", "GJ_button_01.png", 25.f);
        auto close = CCMenuItemSpriteExtra::create(closeSprite, this,
            menu_selector(URCLAIMLevelEditorLayer::onCloseCodeGate));
        auto menu = CCMenu::create();
        if (submit && close && menu) {
            submit->setPosition({-65.f, -35.f});
            close->setPosition({65.f, -35.f});
            menu->addChild(submit);
            menu->addChild(close);
            panel->addChild(menu);
        }
        auto hint = CCLabelBMFont::create("Enter one of the listed codes", "bigFont.fnt");
        if (hint) { hint->setScale(0.28f); hint->setPosition({0, -72.f}); panel->addChild(hint); }
    }

    void onSubmitDUDCode(CCObject*) {
        auto panel = this->getChildByID("dud-code-panel");
        auto input = panel ? typeinfo_cast<geode::TextInput*>(panel->getChildByID("dud-access-code-input")) : nullptr;
        if (!input) return;
        auto code = input->getString();
        static const std::vector<std::string> codes = {"mega", "ahhh", "dum", "hello", "destroy"};
        if (std::find(codes.begin(), codes.end(), code) == codes.end()) {
            FLAlertLayer::create("2.3 DUD", "Invalid code. Check the spelling and try again.", "OK")->show();
            return;
        }
        m_fields->m_codeUnlocked = true;
        onCloseCodeGate(nullptr);
        onOpenDUD(nullptr);
    }

    void onCloseCodeGate(CCObject*) {
        if (auto panel = this->getChildByID("dud-code-panel")) panel->removeFromParent();
    }

    void onOpenDUD(CCObject*) {
        if (this->getChildByID("dud-free-panel")) return;
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        if (!panel) return;
        panel->setID("dud-free-panel");
        panel->setPosition({size.width * 0.5f, size.height * 0.5f});
        this->addChild(panel, 3500);

        // Mega Hack-inspired cascading columns: compact dark panels,
        // vivid pink category bars, and feature rows extending downward.
        auto backdrop = CCLayerColor::create({8, 8, 10, 185}, size.width, size.height);
        if (backdrop) {
            backdrop->setPosition({-size.width * 0.5f, -size.height * 0.5f});
            panel->addChild(backdrop);
        }
        auto title = CCLabelBMFont::create("MEGA HACK", "goldFont.fnt");
        if (title) {
            title->setAnchorPoint({0.f, 0.5f});
            title->setPosition({-size.width * 0.47f, size.height * 0.43f});
            title->setScale(0.48f);
            panel->addChild(title);
        }

        struct Column {
            char const* heading;
            std::vector<char const*> rows;
        };
        std::vector<Column> columns = {
            {"MEGA HACK", {"Auto Practice", "Practice Mode", "Instant Complete", "No Death Effect", "No Particles", "Show Hitboxes", "Show Layout"}},
            {"PLAYER", {"God Mode", "No Clip", "Speedhack", "Player 2x Speed", "Jumps Bypass", "No Gravity", "Freeze Player"}},
            {"CREATOR", {"Editor Trail", "Editor Hitboxes", "StartPos Support", "Multiple Trails", "Show Grid", "Snap to Grid"}},
            {"CONTROLLER", {"No Input", "Always Dash", "Dash When Press", "Hold to Dash", "Ignore ESC", "Mouse Input", "Touch Input"}},
            {"LEVEL", {"No Coins", "Coins Always", "Collect All Coins", "Unlock All Icons", "Unlock All Colors", "Instant Rewards"}},
            {"STATUS", {"FPS Counter", "CPS Counter", "Frame Counter", "Percentage", "Attempts", "Jumps", "Position", "Level Time", "Session Time", "Clock", "Best Run", "Replay State"}},
            {"RECORDING", {"Replay Recording", "Replay Playback", "Auto Clicker", "Replay Input Blocking", "Replay Saving", "Show Bot Clicks"}},
            {"UTILITY", {"Quick Restart", "Reset Level", "Practice Music", "Speed Test", "Text Mode", "Custom FPS"}},
            {"BOT", {"Bot Recorder", "Record", "Save", "Play", "Stop", "About", "Close"}}
        };

        const float gap = 3.f;
        const float colWidth = std::max(68.f, std::min(142.f, (size.width * 0.97f - gap * 8.f) / 9.f));
        const float top = size.height * 0.40f;
        const float headerH = 22.f;
        const float rowH = 17.f;
        float x = -((colWidth * 9.f + gap * 8.f) * 0.5f);
        for (size_t i = 0; i < columns.size(); ++i) {
            auto const& column = columns[i];
            float height = headerH + rowH * static_cast<float>(column.rows.size()) + 10.f;
            auto body = CCLayerColor::create({23, 23, 26, 245}, colWidth, height);
            if (body) {
                body->setAnchorPoint({0.f, 1.f});
                body->setPosition({x, top});
                panel->addChild(body);
                auto bar = CCLayerColor::create({220, 35, 91, 255}, colWidth, headerH);
                if (bar) {
                    bar->setAnchorPoint({0.f, 1.f});
                    bar->setPosition({0.f, height - headerH});
                    body->addChild(bar);
                }
                auto heading = CCLabelBMFont::create(column.heading, "bigFont.fnt");
                if (heading) {
                    heading->setAnchorPoint({0.f, 0.5f});
                    heading->setPosition({6.f, height - headerH * 0.5f});
                    heading->setScale(0.23f);
                    body->addChild(heading);
                }
                auto rowMenu = CCMenu::create();
                if (rowMenu) {
                    rowMenu->setPosition({colWidth * 0.5f, 0.f});
                    body->addChild(rowMenu, 5);
                    for (size_t j = 0; j < column.rows.size(); ++j) {
                        int featureID = static_cast<int>(i * 100 + j);
                        auto rowSprite = ButtonSprite::create(
                            fmt::format("{}  OFF", column.rows[j]).c_str(),
                            static_cast<int>(colWidth - 8.f), 0, 0.30f,
                            true, "chatFont.fnt", "GJ_button_04.png", 18.f
                        );
                        if (!rowSprite) continue;
                        auto item = CCMenuItemSpriteExtra::create(
                            rowSprite, this,
                            menu_selector(URCLAIMLevelEditorLayer::onDUDFeatureToggle)
                        );
                        if (!item) continue;
                        item->setTag(featureID);
                        item->setPosition({0.f, height - headerH - 9.f - rowH * static_cast<float>(j)});
                        rowMenu->addChild(item);
                    }
                }
            }
            x += colWidth + gap;
        }

        // Compact recorder panel at lower-left, styled to match the reference.
        auto addMiniPanel = [&](char const* headingText, std::vector<char const*> lines,
                                float px, float py, float pw) {
            float ph = 25.f + static_cast<float>(lines.size()) * 19.f;
            auto box = CCLayerColor::create({18, 18, 21, 248}, pw, ph);
            if (!box) return;
            box->setPosition({px, py});
            panel->addChild(box, 2);
            auto bar = CCLayerColor::create({220, 35, 91, 255}, pw, 22.f);
            if (bar) { bar->setPosition({0.f, ph - 22.f}); box->addChild(bar); }
            auto head = CCLabelBMFont::create(headingText, "bigFont.fnt");
            if (head) { head->setAnchorPoint({0.f, 0.5f}); head->setPosition({6.f, ph - 11.f}); head->setScale(0.28f); box->addChild(head); }
            for (size_t k = 0; k < lines.size(); ++k) {
                auto label = CCLabelBMFont::create(lines[k], "chatFont.fnt");
                if (label) {
                    label->setAnchorPoint({0.f, 0.5f});
                    label->setPosition({7.f, ph - 31.f - 19.f * static_cast<float>(k)});
                    label->setScale(0.31f);
                    label->setColor({235, 235, 238});
                    box->addChild(label);
                }
            }
        };
        addMiniPanel("BOT RECORDER", {"[ ] RECORD     [ ] SAVE", "[>] PLAY       [ ] STOP"},
                     -size.width * 0.48f, -size.height * 0.43f, std::min(230.f, size.width * 0.31f));
        addMiniPanel("2.3 DUD FEATURES", {"Replay Recording", "Replay Playback", "Auto Clicker",
                     "Frame Counter", "FPS Counter", "Show Bot Clicks", "Editor Hitboxes", "Multiple Trails", "StartPos Support"},
                     -size.width * 0.48f, -size.height * 0.42f + 66.f, std::min(230.f, size.width * 0.31f));
        addMiniPanel("LIVE STATUS", {"FPS: --   CPS: --", "Frame: --   %: --", "Attempts: --",
                     "Jumps: --   Position: --", "Level Time: --", "Replay: OFF"},
                     size.width * 0.34f, -size.height * 0.43f, std::min(190.f, size.width * 0.30f));

        auto closeSprite = ButtonSprite::create("CLOSE", 90, 0, 0.42f, true, "goldFont.fnt", "GJ_button_01.png", 20.f);
        auto close = CCMenuItemSpriteExtra::create(closeSprite, this,
            menu_selector(URCLAIMLevelEditorLayer::onDUDClose));
        auto menu = CCMenu::create();
        if (close && menu) {
            menu->addChild(close);
            menu->setPosition({size.width * 0.44f, -size.height * 0.43f});
            panel->addChild(menu);
        }
    }

    void onDUDFeatureToggle(CCObject* sender) {
        auto item = typeinfo_cast<CCMenuItem*>(sender);
        if (!item) return;
        int id = item->getTag();
        auto it = m_fields->m_enabledFeatures.find(id);
        bool enabled = it == m_fields->m_enabledFeatures.end();
        if (enabled) m_fields->m_enabledFeatures.insert(id);
        else m_fields->m_enabledFeatures.erase(it);
        item->setColor(enabled ? ccColor3B{90, 220, 120} : ccColor3B{255, 255, 255});
    }

    void addDUDButton(CCNode* panel, char const* text, SEL_MenuHandler callback, float y) {
        auto sprite = ButtonSprite::create(text, 180, 0, 0.48f, true, "goldFont.fnt", "GJ_button_01.png", 25.f);
        if (!sprite) return;
        auto item = CCMenuItemSpriteExtra::create(sprite, this, callback);
        auto menu = CCMenu::create();
        if (!item || !menu) return;
        menu->addChild(item);
        menu->setPosition({0, y});
        panel->addChild(menu);
    }

    void onDUDStats(CCObject*) {
        auto director = CCDirector::sharedDirector();
        director->setDisplayStats(!director->isDisplayStats());
        FLAlertLayer::create("2.3 DUD", director->isDisplayStats()
            ? "Performance stats enabled (FPS and draw calls)." 
            : "Performance stats disabled.", "OK")->show();
    }
    void onDUDIconKit(CCObject*) { onDUDClose(nullptr); onOpenKit(nullptr); }
    void onDUDClose(CCObject*) {
        if (auto panel = this->getChildByID("dud-free-panel")) panel->removeFromParent();
    }

    void onOpenKit(CCObject*) {
        if (getPanel()) return;

        refreshPackList();
        refreshPackIcons();
        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        if (!panel) return;
        panel->setID("urclaim-icon-kit-panel");
        auto uiScale = std::min(1.0f, size.height / 520.0f);
        panel->setScale(uiScale);
        panel->setPosition({size.width * 0.5f, size.height * 0.5f});
        this->addChild(panel, 3000);

        auto background = CCLayerColor::create(
            {15, 15, 15, 245}, size.width / uiScale, size.height / uiScale);
        if (background) {
            background->setPosition({-size.width / (2.f * uiScale), -size.height / (2.f * uiScale)});
            panel->addChild(background, -1);
        }

        auto title = CCLabelBMFont::create("URCLAIM ICON KIT", "goldFont.fnt");
        if (title) {
            title->setScale(0.48f);
            title->setPosition({0, 178});
            panel->addChild(title);
        }

        auto preview = SimplePlayer::create(m_fields->m_iconID);
        if (preview) {
            preview->setScale(1.0f);
            preview->setPosition({0, 137});
            panel->addChild(preview, 2, 20);
            refreshPreview(panel);
        }

        addPackSelector(panel);
        addPanelButton(panel, "TYPE <", menu_selector(URCLAIMLevelEditorLayer::onTypePrev), 92);
        addPanelButton(panel, "TYPE >", menu_selector(URCLAIMLevelEditorLayer::onTypeNext), 62);
        addGridButtons(panel);
        addPanelButton(panel, "PACK ICON <", menu_selector(URCLAIMLevelEditorLayer::onPackPrev), -30);
        addPanelButton(panel, "PACK ICON >", menu_selector(URCLAIMLevelEditorLayer::onPackNext), -60);
        addPanelButton(panel, "PRIMARY COLOR", menu_selector(URCLAIMLevelEditorLayer::onPrimary), -95);
        addPanelButton(panel, "SECONDARY COLOR", menu_selector(URCLAIMLevelEditorLayer::onSecondary), -125);
        addPanelButton(panel, "GLOW COLOR", menu_selector(URCLAIMLevelEditorLayer::onGlow), -155);
        addPanelButton(panel, "OK - APPLY", menu_selector(URCLAIMLevelEditorLayer::onApply), -190);
        addPanelButton(panel, "CLOSE", menu_selector(URCLAIMLevelEditorLayer::onCloseKit), -220);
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
        auto type = static_cast<IconType>(m_fields->m_iconType);
        preview->updatePlayerFrame(m_fields->m_iconID, type);
        if (m_fields->m_usingPackIcon && m_fields->m_packIconIndex >= 0 && m_fields->m_packIconIndex < static_cast<int>(m_fields->m_packIcons.size())) {
            more_icons::updateSimplePlayer(preview, m_fields->m_packIcons[m_fields->m_packIconIndex]);
        }
        preview->setColors(palette[m_fields->m_primary], palette[m_fields->m_secondary]);
        preview->enableCustomGlowColor(palette[m_fields->m_glow]);
        preview->updateColors();
    }

    void updatePanelText(CCNode* panel) {
        std::string selected = fmt::format("{} ID:{}", iconNames[m_fields->m_iconType], m_fields->m_iconID);
        if (m_fields->m_usingPackIcon) {
            if (m_fields->m_packIconIndex >= 0 && m_fields->m_packIconIndex < static_cast<int>(m_fields->m_packIcons.size())) {
                selected = m_fields->m_packIcons[m_fields->m_packIconIndex]->getName();
            } else {
                selected = "No matching icons in this pack";
            }
        }
        auto label = CCLabelBMFont::create(
            fmt::format("{}  P:{} S:{} G:{}", selected,
                m_fields->m_primary + 1, m_fields->m_secondary + 1, m_fields->m_glow + 1).c_str(),
            "bigFont.fnt");
        if (!label) return;
        label->setScale(0.27f);
        label->setPosition({0, 88});
        panel->addChild(label, 3, 21);
    }

    void refreshPackList() {
        m_fields->m_packIDs.clear();
        m_fields->m_packNames.clear();
        if (!Loader::get()->isModLoaded("hiimjustin000.more_icons")) return;
        for (auto const& [type, icons] : more_icons::getAllIcons()) {
            for (auto const& info : icons) {
                if (!info.inTexturePack() || info.getPackID().empty()) continue;
                if (std::find(m_fields->m_packIDs.begin(), m_fields->m_packIDs.end(), info.getPackID()) == m_fields->m_packIDs.end()) {
                    m_fields->m_packIDs.push_back(info.getPackID());
                    m_fields->m_packNames.push_back(info.getPackName().empty() ? info.getPackID() : info.getPackName());
                }
            }
        }
        if (m_fields->m_packIndex >= static_cast<int>(m_fields->m_packIDs.size())) m_fields->m_packIndex = 0;
    }

    void refreshPackIcons() {
        m_fields->m_packIcons.clear();
        m_fields->m_packIconIndex = 0;
        if (!Loader::get()->isModLoaded("hiimjustin000.more_icons") || m_fields->m_packIDs.empty()) return;
        auto const& all = more_icons::getAllIcons();
        auto found = all.find(static_cast<IconType>(m_fields->m_iconType));
        if (found == all.end()) return;
        for (auto const& info : found->second) {
            if (info.inTexturePack() && info.getPackID() == m_fields->m_packIDs[m_fields->m_packIndex]) {
                m_fields->m_packIcons.push_back(const_cast<IconInfo*>(&info));
            }
        }
    }

    void addPackSelector(CCNode* panel) {
        std::string label = "PACK: NONE";
        if (!m_fields->m_packNames.empty() && m_fields->m_packIndex < static_cast<int>(m_fields->m_packNames.size())) {
            label = fmt::format("PACK: {}", m_fields->m_packNames[m_fields->m_packIndex]);
        }
        auto sprite = ButtonSprite::create(label.c_str(), 110, 0, 0.34f, true,
            "goldFont.fnt", "GJ_button_01.png", 25.0f);
        if (!sprite) return;
        auto item = CCMenuItemSpriteExtra::create(sprite, this,
            menu_selector(URCLAIMLevelEditorLayer::onNextPack));
        auto menu = CCMenu::create();
        if (!item || !menu) return;
        menu->addChild(item);
        menu->setPosition({65, 155});
        menu->setTag(30);
        panel->addChild(menu);
    }

    void addGridButtons(CCNode* panel) {
        auto menu = CCMenu::create();
        if (!menu) return;
        menu->setPosition({0, 0});
        int first = ((m_fields->m_iconID - 1) / 8) * 8 + 1;
        for (int i = 0; i < 8; ++i) {
            int id = first + i;
            auto buttonSprite = ButtonSprite::create(fmt::format("{}", id).c_str(), 42, 0, 0.36f, true,
                "goldFont.fnt", "GJ_button_01.png", 25.0f);
            if (!buttonSprite) continue;
            auto item = CCMenuItemSpriteExtra::create(buttonSprite, this,
                menu_selector(URCLAIMLevelEditorLayer::onGridSelect));
            if (!item) continue;
            item->setTag(id);
            item->setPosition({-78.0f + (i % 4) * 52.0f, 26.0f - (i / 4) * 35.0f});
            menu->addChild(item);
        }
        panel->addChild(menu, 4, 40);
    }

    void refreshKit() {
        auto panel = getPanel();
        if (!panel) return;
        if (auto old = panel->getChildByTag(21)) old->removeFromParent();
        if (auto grid = panel->getChildByTag(40)) grid->removeFromParent();
        refreshPreview(panel);
        addGridButtons(panel);
        updatePanelText(panel);
    }

    void onGridSelect(CCObject* sender) {
        auto item = typeinfo_cast<CCMenuItem*>(sender);
        if (!item) return;
        m_fields->m_iconID = item->getTag();
        m_fields->m_usingPackIcon = false;
        refreshKit();
    }

    void onApply(CCObject*) {
        if (!m_editorUI) return;

        // GD stores a single selection separately from multi-selection.
        std::vector<GameObject*> selected;
        if (m_editorUI->m_selectedObject) selected.push_back(m_editorUI->m_selectedObject);
        if (m_editorUI->m_selectedObjects) {
            for (int i = 0; i < m_editorUI->m_selectedObjects->count(); ++i) {
                auto object = static_cast<GameObject*>(m_editorUI->m_selectedObjects->objectAtIndex(i));
                if (object && std::find(selected.begin(), selected.end(), object) == selected.end())
                    selected.push_back(object);
            }
        }
        if (selected.empty()) {
            FLAlertLayer::create("URCLAIM ICON KIT",
                "First place and select a block in the editor. ICON KIT will replace that selection with the chosen icon artwork.",
                "OK")->show();
            return;
        }

        // Anchor the generated artwork at the center of the first selected block.
        auto center = selected.front()->getPosition();
        m_editorUI->deselectAll();
        for (auto object : selected) m_editorUI->deleteObject(object, false);

        // A compact 9x9 pixel-art stamp is made from real editor objects.
        // Each mode has its own silhouette; the chosen icon ID changes its details.
        static const char* shapes[ICON_COUNT][9] = {
            {"..#####..",".##...##.","##.....##","##.....##","##.....##","##.....##",".##...##.","..#####..","........."}, // Cube
            {"....#....","...###...","..#####..","#########","..#####..","...###...","....#....",".........","........."}, // Ship
            {"...###...","..#####..",".#######.","#########","#########","#########",".#######.","..#####...","...###..."}, // Ball
            {"..#####..",".#######.","#########","##.###.##","#########","..#####..","...###...",".........","........."}, // UFO
            {"#........","##.......",".##......","..##.....","...##....","....##...",".....##..","......##.",".......#."}, // Wave
            {"..#####..",".##...##.","##.....##","##.###.##","##.....##",".##...##.","..#####..","...###...","...###..."}, // Robot
            {"##.....##",".##...##.","..##.##..","...###...","...###...","..##.##..",".##...##.","##.....##","........."}, // Spider
            {"...###...","..#####..",".##...##.","##.....##","##.....##",".##...##.","..#####..","...###...","........."}  // Swing
        };

        auto primary = palette[m_fields->m_primary];
        auto secondary = palette[m_fields->m_secondary];
        auto glow = palette[m_fields->m_glow];
        int made = 0;
        constexpr float PIXEL_STEP = 3.2f;
        constexpr float PIXEL_SCALE = 0.105f;

        for (int row = 0; row < 9; ++row) {
            for (int col = 0; col < 9; ++col) {
                char pixel = shapes[m_fields->m_iconType][row][col];
                if (pixel == '.' || pixel == '\0') continue;

                // Small ID-dependent cutouts/details make different kit entries distinct.
                bool accent = ((row * 7 + col * 11 + m_fields->m_iconID) % 5) == 0;
                auto object = this->createObject(1, {
                    center.x + (col - 4) * PIXEL_STEP,
                    center.y + (4 - row) * PIXEL_STEP
                }, true);
                if (!object) continue;
                object->setScale(PIXEL_SCALE);
                object->setObjectColor(accent ? secondary : primary);
                object->setGlowColor(glow);
                object->m_customGlowColor = true;
                object->m_hasNoGlow = false;
                object->m_isSelected = false;
                ++made;
            }
        }

        if (made == 0) {
            FLAlertLayer::create("URCLAIM ICON KIT", "Could not create the icon artwork.", "OK")->show();
            return;
        }

        FLAlertLayer::create("URCLAIM ICON KIT",
            fmt::format("Placed {} editor objects as your selected {} artwork. The artwork is part of the level.", made, iconNames[m_fields->m_iconType]).c_str(),
            "OK")->show();
        onCloseKit(nullptr);
    }

    void onTypePrev(CCObject*) {
        m_fields->m_iconType = (m_fields->m_iconType + ICON_COUNT - 1) % ICON_COUNT;
        if (m_fields->m_usingPackIcon) refreshPackIcons();
        refreshKit();
    }
    void onTypeNext(CCObject*) {
        m_fields->m_iconType = (m_fields->m_iconType + 1) % ICON_COUNT;
        if (m_fields->m_usingPackIcon) refreshPackIcons();
        refreshKit();
    }
    void onIconPrev(CCObject*) {
        m_fields->m_usingPackIcon = false;
        m_fields->m_iconID = m_fields->m_iconID <= 1 ? MAX_ICON_ID : m_fields->m_iconID - 1;
        refreshKit();
    }
    void onIconNext(CCObject*) {
        m_fields->m_usingPackIcon = false;
        m_fields->m_iconID = m_fields->m_iconID >= MAX_ICON_ID ? 1 : m_fields->m_iconID + 1;
        refreshKit();
    }
    void onNextPack(CCObject*) {
        refreshPackList();
        if (!m_fields->m_packIDs.empty()) m_fields->m_packIndex = (m_fields->m_packIndex + 1) % static_cast<int>(m_fields->m_packIDs.size());
        m_fields->m_usingPackIcon = true;
        refreshPackIcons();
        if (auto panel = getPanel()) {
            if (auto menu = panel->getChildByTag(30)) menu->removeFromParent();
            addPackSelector(panel);
        }
        refreshKit();
    }
    void onPackPrev(CCObject*) {
        m_fields->m_usingPackIcon = true;
        if (!m_fields->m_packIcons.empty()) m_fields->m_packIconIndex = (m_fields->m_packIconIndex + static_cast<int>(m_fields->m_packIcons.size()) - 1) % static_cast<int>(m_fields->m_packIcons.size());
        refreshKit();
    }
    void onPackNext(CCObject*) {
        m_fields->m_usingPackIcon = true;
        if (!m_fields->m_packIcons.empty()) m_fields->m_packIconIndex = (m_fields->m_packIconIndex + 1) % static_cast<int>(m_fields->m_packIcons.size());
        refreshKit();
    }
    void onPrimary(CCObject*) {
        m_fields->m_primary = (m_fields->m_primary + 1) % PALETTE_COUNT;
        refreshKit();
    }
    void onSecondary(CCObject*) {
        m_fields->m_secondary = (m_fields->m_secondary + 1) % PALETTE_COUNT;
        refreshKit();
    }
    void onGlow(CCObject*) {
        m_fields->m_glow = (m_fields->m_glow + 1) % PALETTE_COUNT;
        refreshKit();
    }
    void onCloseKit(CCObject*) {
        if (auto panel = getPanel()) panel->removeFromParent();
    }
};


class $modify(URCLAIMTouchDisplayLayer, PlayLayer) {
    struct Fields {
        CCDrawNode* m_touchMarker = nullptr;
    };

    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;
        m_fields->m_touchMarker = CCDrawNode::create();
        if (m_fields->m_touchMarker) {
            m_fields->m_touchMarker->setID("dud-android-touch-indicator");
            m_fields->m_touchMarker->setPosition(CCPointZero);
            this->addChild(m_fields->m_touchMarker, 10000);
        }
        return true;
    }

    bool ccTouchBegan(CCTouch* touch, CCEvent* event) override {
        bool handled = PlayLayer::ccTouchBegan(touch, event);
        if (Mod::get()->getSettingValue<bool>("show-android-clicks") &&
            m_fields->m_touchMarker && touch) {
            auto point = this->convertToNodeSpace(touch->getLocation());
            auto marker = m_fields->m_touchMarker;
            marker->stopAllActions();
            marker->clear();
            marker->setOpacity(255);
            marker->drawDot(point, 15.f, ccc4f(1.f, 0.20f, 0.38f, 0.42f));
            marker->drawDot(point, 5.f, ccc4f(1.f, 1.f, 1.f, 0.95f));
            marker->runAction(CCSequence::create(
                CCDelayTime::create(0.10f),
                CCFadeOut::create(0.24f),
                nullptr
            ));
        }
        return handled;
    }
};

$execute {
    log::info("Mega Hack community mod by Absolute loaded.");
}
