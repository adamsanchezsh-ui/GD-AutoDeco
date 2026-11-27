#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/binding/GameObject.hpp>

using namespace geode::prelude;

struct Template {
    const char* name;
    int bg;
    int ground;
    ccColor3B spikeCol;
    ccColor3B blockCol;
    bool hell;
};

static std::vector<Template> g_templates = {
    {"Modern Clean", 13, 7, {170,200,255}, {90,130,190}, false},
    {"Classic 1.9", 1, 1, {255,90,90}, {160,70,70}, false},
    {"Neon Glow", 18, 12, {0,255,210}, {255,20,140}, false},
    {"Minimal Dark", 10, 5, {95,95,115}, {35,35,45}, false},
    {"Atmospheric", 15, 9, {190,140,255}, {70,50,110}, false},
    {"Locked In Gluttony", 10, 5, {230,35,30}, {85,20,18}, true},
    {"Infernal", 10, 5, {255,50,40}, {50,12,12}, true},
    {"Frozen Hell", 14, 8, {180,220,255}, {40,50,70}, false},
};

static int g_selected = 5;

static void applyTemplate(LevelEditorLayer* editor, Template const& t) {
    if (!editor || !editor->m_levelSettings) return;

    // Save settings
    editor->m_levelSettings->m_backgroundIndex = t.bg;
    editor->m_levelSettings->m_groundIndex = t.ground;

    // Force editor to rebuild background + ground so you actually see the change
    editor->createBackground(t.bg);
    editor->createGroundLayer(t.ground, editor->m_levelSettings->m_groundLineIndex);
    editor->updateLevelColors();

    if (!editor->m_objects) {
        log::info("Applied BG/ground only (no objects)");
        return;
    }

    static const int spikes[] = {
        8, 39, 103, 392, 393, 394, 395, 396, 397, 398,
        458, 459, 460, 461, 462, 463, 464, 465, 1011, 1012, 1013
    };
    static const int blocks[] = {
        1, 2, 3, 4, 5, 6, 7, 40, 41, 42, 43, 44, 45, 46, 47
    };

    int spikeCount = 0;
    int blockCount = 0;

    for (auto* obj : CCArrayExt<GameObject*>(editor->m_objects)) {
        if (!obj) continue;
        int id = obj->m_objectID;

        bool isSpike = false;
        for (int s : spikes) if (s == id) { isSpike = true; break; }

        bool isBlock = false;
        for (int b : blocks) if (b == id) { isBlock = true; break; }

        if (isSpike) {
            obj->setObjectColor(t.spikeCol);
            obj->setColor(t.spikeCol);
            ++spikeCount;
        } else if (isBlock) {
            obj->setObjectColor(t.blockCol);
            obj->setColor(t.blockCol);
            ++blockCount;
        }
    }

    log::info("Applied '{}' | spikes={} blocks={} bg={} ground={}",
        t.name, spikeCount, blockCount, t.bg, t.ground);
}

class AutoDecoPopup : public FLAlertLayer {
public:
    static AutoDecoPopup* create() {
        auto ret = new AutoDecoPopup();
        if (ret && ret->init()) {
            ret->autorelease();
            return ret;
        }
        CC_SAFE_DELETE(ret);
        return nullptr;
    }

    bool init() {
        if (!FLAlertLayer::init(100)) return false;

        auto winSize = CCDirector::get()->getWinSize();

        auto bg = CCScale9Sprite::create("GJ_square01.png");
        bg->setContentSize({380.f, 300.f});
        bg->setPosition(winSize / 2);
        m_mainLayer->addChild(bg);

        auto title = CCLabelBMFont::create("AutoDeco", "bigFont.fnt");
        title->setScale(0.65f);
        title->setPosition({winSize.width / 2, winSize.height / 2 + 120.f});
        m_mainLayer->addChild(title);

        auto menu = CCMenu::create();
        menu->setPosition({0, 0});

        float y = winSize.height / 2 + 70.f;
        for (int i = 0; i < (int)g_templates.size(); i++) {
            auto& t = g_templates[i];
            std::string name = t.hell ? std::string("> ") + t.name + " <" : t.name;

            auto label = CCLabelBMFont::create(name.c_str(), "bigFont.fnt");
            label->setScale(0.38f);
            if (i == g_selected) {
                label->setColor(t.hell ? ccColor3B{255, 80, 50} : ccColor3B{100, 255, 150});
            } else {
                label->setColor(t.hell ? ccColor3B{200, 90, 70} : ccColor3B{200, 200, 200});
            }

            auto btn = CCMenuItemSpriteExtra::create(label, this, menu_selector(AutoDecoPopup::onSelect));
            btn->setTag(i);
            btn->setPosition({winSize.width / 2, y - i * 24.f});
            menu->addChild(btn);
        }

        auto applyBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Apply", "bigFont.fnt", "GJ_button_01.png", 0.6f),
            this, menu_selector(AutoDecoPopup::onApply)
        );
        applyBtn->setPosition({winSize.width / 2 - 80.f, winSize.height / 2 - 120.f});
        menu->addChild(applyBtn);

        auto closeBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Close", "bigFont.fnt", "GJ_button_06.png", 0.6f),
            this, menu_selector(AutoDecoPopup::onClose)
        );
        closeBtn->setPosition({winSize.width / 2 + 80.f, winSize.height / 2 - 120.f});
        menu->addChild(closeBtn);

        m_mainLayer->addChild(menu);
        this->setTouchEnabled(true);
        this->setKeypadEnabled(true);
        return true;
    }

    void onSelect(CCObject* sender) {
        g_selected = static_cast<CCNode*>(sender)->getTag();
    }

    void onApply(CCObject*) {
        auto editor = LevelEditorLayer::get();
        if (!editor) {
            FLAlertLayer::create("Error", "Open the level editor first!", "OK")->show();
            return;
        }
        applyTemplate(editor, g_templates[g_selected]);
        this->keyBackClicked();

        auto& t = g_templates[g_selected];
        std::string msg = t.hell
            ? std::string("<cr>") + t.name + "</c> applied!\nWelcome to Hell."
            : std::string("Applied: ") + t.name;
        FLAlertLayer::create("AutoDeco", msg, "OK")->show();
    }

    void onClose(CCObject*) {
        this->keyBackClicked();
    }
};

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto autoDecoBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AD", "bigFont.fnt", "GJ_button_01.png", 0.35f),
            this,
            menu_selector(MyEditorUI::onAutoDeco)
        );
        autoDecoBtn->setScale(0.85f);

        auto selectBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("All", "bigFont.fnt", "GJ_button_02.png", 0.35f),
            this,
            menu_selector(MyEditorUI::onSelectAll)
        );
        selectBtn->setScale(0.85f);

        bool added = false;
        const char* leftMenus[] = {
            "toolbar-menu",
            "left-toolbar-menu",
            "playtest-menu",
            "settings-menu",
            "editor-buttons-menu"
        };

        for (auto id : leftMenus) {
            if (auto menu = typeinfo_cast<CCMenu*>(this->getChildByID(id))) {
                menu->addChild(autoDecoBtn);
                menu->addChild(selectBtn);
                menu->updateLayout();
                added = true;
                break;
            }
        }

        if (!added) {
            auto winSize = CCDirector::get()->getWinSize();
            auto menu = CCMenu::create();
            menu->setID("autodeco-menu"_spr);
            menu->setPosition({55.f, winSize.height * 0.42f});
            autoDecoBtn->setPosition({0.f, 18.f});
            selectBtn->setPosition({0.f, -18.f});
            menu->addChild(autoDecoBtn);
            menu->addChild(selectBtn);
            this->addChild(menu);
        }

        return true;
    }

    void onAutoDeco(CCObject*) {
        AutoDecoPopup::create()->show();
    }

    void onSelectAll(CCObject*) {
        this->selectAll();
    }
};

$on_mod(Loaded) {
    log::info("AutoDeco loaded");
}