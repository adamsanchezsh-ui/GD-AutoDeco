#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/binding/GameObject.hpp>
#include <cmath>

using namespace geode::prelude;

struct Template {
    const char* name;
    int bg;
    int ground;
    ccColor3B spikeCol;
    ccColor3B blockCol;
    ccColor3B glowCol;
    bool hell;
};

static std::vector<Template> g_templates = {
    {"Modern Clean", 13, 7, {170,200,255}, {90,130,190}, {200,230,255}, false},
    {"Classic 1.9", 1, 1, {255,90,90}, {160,70,70}, {255,180,100}, false},
    {"Neon Glow", 18, 12, {0,255,210}, {255,20,140}, {80,255,255}, false},
    {"Minimal Dark", 10, 5, {95,95,115}, {35,35,45}, {120,120,150}, false},
    {"Atmospheric", 15, 9, {190,140,255}, {70,50,110}, {170,130,255}, false},
    {"Locked In Gluttony", 10, 5, {230,35,30}, {85,20,18}, {255,95,25}, true},
    {"Infernal", 10, 5, {255,50,40}, {50,12,12}, {255,70,20}, true},
    {"Frozen Hell", 14, 8, {180,220,255}, {40,50,70}, {255,80,80}, false},
};

static int g_selected = 5;

// Common glow / detail / fire object IDs
static const int GLOW_STRAIGHT = 1011;
static const int GLOW_CORNER = 1012;
static const int GLOW_SMALL = 1009;
static const int GLOW_MEDIUM = 503;
static const int FIRE_LARGE = 920;
static const int FIRE_THIN = 923;
static const int DETAIL_3DL = 507;

static bool isSpike(int id) {
    static const int ids[] = {
        8, 39, 103, 392, 393, 394, 395, 396, 397, 398,
        458, 459, 460, 461, 462, 463, 464, 465, 1011, 1012, 1013
    };
    for (int s : ids) if (s == id) return true;
    return false;
}

static bool isSolidBlock(int id) {
    static const int ids[] = {
        1, 2, 3, 4, 5, 6, 7, 40, 41, 42, 43, 44, 45, 46, 47,
        211, 212, 213, 215, 216, 217, 218, 219, 220
    };
    for (int b : ids) if (b == id) return true;
    return false;
}

static void colorObject(GameObject* obj, ccColor3B col) {
    if (!obj) return;
    obj->setObjectColor(col);
    obj->setColor(col);
}

static void placeDeco(LevelEditorLayer* editor, int objID, CCPoint pos, ccColor3B col, float scale = 1.f) {
    auto* obj = editor->createObject(objID, pos, true);
    if (!obj) return;
    colorObject(obj, col);
    if (scale != 1.f) {
        obj->setScale(scale);
    }
    // put deco slightly behind structure
    obj->m_zOrder = -2;
}

static void applyTemplate(LevelEditorLayer* editor, Template const& t) {
    if (!editor || !editor->m_levelSettings) return;

    // Background + ground
    editor->m_levelSettings->m_backgroundIndex = t.bg;
    editor->m_levelSettings->m_groundIndex = t.ground;
    editor->createBackground(t.bg);
    editor->createGroundLayer(t.ground, editor->m_levelSettings->m_groundLineIndex);
    editor->updateLevelColors();

    if (!editor->m_objects) {
        log::info("No objects in level");
        return;
    }

    // Snapshot of existing objects so we don't iterate newly created ones forever
    std::vector<GameObject*> existing;
    existing.reserve(editor->m_objects->count());
    for (auto* obj : CCArrayExt<GameObject*>(editor->m_objects)) {
        if (obj) existing.push_back(obj);
    }

    int colored = 0;
    int placed = 0;

    for (auto* obj : existing) {
        int id = obj->m_objectID;
        auto pos = obj->getPosition();

        if (isSpike(id)) {
            colorObject(obj, t.spikeCol);
            ++colored;

            // glow under / behind spikes
            placeDeco(editor, GLOW_SMALL, pos + CCPoint{0.f, -8.f}, t.glowCol, 0.7f);
            ++placed;

            if (t.hell) {
                placeDeco(editor, FIRE_THIN, pos + CCPoint{0.f, 12.f}, t.glowCol, 0.55f);
                ++placed;
            }
        }
        else if (isSolidBlock(id)) {
            colorObject(obj, t.blockCol);
            ++colored;

            // glow along blocks (looks like outline/glow)
            placeDeco(editor, GLOW_STRAIGHT, pos, t.glowCol, 0.9f);
            ++placed;

            // occasional corner glow
            if (((int)pos.x + (int)pos.y) % 60 == 0) {
                placeDeco(editor, GLOW_CORNER, pos + CCPoint{15.f, 15.f}, t.glowCol, 0.75f);
                ++placed;
            }

            // hell theme: fire on some blocks
            if (t.hell && ((int)pos.x % 90 == 0)) {
                placeDeco(editor, FIRE_LARGE, pos + CCPoint{0.f, 20.f}, t.glowCol, 0.5f);
                ++placed;
            }

            // light 3DL accent
            if (((int)pos.x) % 120 == 0) {
                placeDeco(editor, DETAIL_3DL, pos + CCPoint{0.f, 5.f}, t.blockCol, 0.8f);
                ++placed;
            }
        }
    }

    log::info("Applied '{}' | colored={} | deco placed={}", t.name, colored, placed);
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
            ? std::string("<cr>") + t.name + "</c> applied!\nGlow + fire deco added."
            : std::string("Applied: ") + t.name + "\nGlow deco placed on structure.";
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

        auto winSize = CCDirector::get()->getWinSize();
        auto menu = CCMenu::create();
        menu->setID("autodeco-menu"_spr);
        menu->setPosition({55.f, winSize.height * 0.42f});
        autoDecoBtn->setPosition({0.f, 18.f});
        selectBtn->setPosition({0.f, -18.f});
        menu->addChild(autoDecoBtn);
        menu->addChild(selectBtn);
        this->addChild(menu);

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