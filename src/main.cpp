#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/GJSpriteColor.hpp>

using namespace geode::prelude;

struct Template {
    const char* name;
    int bg;
    int ground;
    ccColor3B spikeCol;
    ccColor3B blockCol;
    ccColor3B glowCol;
    ccColor3B accentCol;
    bool hell;
};

static std::vector<Template> g_templates = {
    {"Modern Clean", 13, 7, {200,220,255}, {70,100,160}, {180,210,255}, {120,160,220}, false},
    {"Classic 1.9", 1, 1, {255,80,80}, {140,50,50}, {255,160,80}, {200,100,60}, false},
    {"Neon Glow", 18, 12, {0,255,220}, {255,0,140}, {0,255,255}, {255,50,180}, false},
    {"Minimal Dark", 10, 5, {140,140,160}, {30,30,40}, {100,100,130}, {70,70,90}, false},
    {"Atmospheric", 15, 9, {210,160,255}, {60,40,100}, {180,120,255}, {140,90,200}, false},
    {"Locked In Gluttony", 10, 5, {255,40,30}, {45,10,10}, {255,90,20}, {200,40,15}, true},
    {"Infernal", 10, 5, {255,55,35}, {30,8,8}, {255,70,15}, {180,30,10}, true},
    {"Frozen Hell", 14, 8, {200,230,255}, {35,40,55}, {255,70,70}, {120,160,220}, false},
};

static int g_selected = 5;

// Glow / fire / detail IDs (real object IDs)
static const int GLOW_L = 1011;
static const int GLOW_LC = 1012;
static const int GLOW_S = 1009;
static const int GLOW_M = 503;
static const int FIRE_L = 920;
static const int FIRE_T = 923;
static const int FIRE_T2 = 924;
static const int DL_TOP = 507;
static const int DL_CORNER = 511;

static bool isSpike(int id) {
    static const int ids[] = {
        8, 39, 103, 392, 393, 394, 395, 396, 397, 398,
        458, 459, 460, 461, 462, 463, 464, 465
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

// Force custom RGB color so it actually shows in editor
static void forceColor(GameObject* obj, ccColor3B col) {
    if (!obj) return;

    obj->setObjectColor(col);
    obj->setColor(col);
    obj->setChildColor(col);

    if (obj->m_baseColor) {
        obj->m_baseColor->m_colorID = 0; // custom
        obj->m_baseColor->m_defaultColorID = 0;
        obj->m_baseColor->m_customColor = col;
        obj->m_baseColor->m_usesCustomBlend = true;
        obj->m_baseColor->m_opacity = 1.f;
        obj->m_baseColor->m_baseOpacity = 1.f;
    }
}

static GameObject* place(LevelEditorLayer* editor, int id, CCPoint pos, ccColor3B col, float scale = 1.f, int z = -3) {
    auto* obj = editor->createObject(id, pos, true);
    if (!obj) return nullptr;
    forceColor(obj, col);
    if (scale != 1.f) obj->setScale(scale);
    obj->m_zOrder = z;
    return obj;
}

static void applyTemplate(LevelEditorLayer* editor, Template const& t) {
    if (!editor || !editor->m_levelSettings) return;

    editor->m_levelSettings->m_backgroundIndex = t.bg;
    editor->m_levelSettings->m_groundIndex = t.ground;
    editor->createBackground(t.bg);
    editor->createGroundLayer(t.ground, editor->m_levelSettings->m_groundLineIndex);
    editor->updateLevelColors();

    if (!editor->m_objects) return;

    std::vector<GameObject*> existing;
    existing.reserve(editor->m_objects->count());
    for (auto* o : CCArrayExt<GameObject*>(editor->m_objects)) {
        if (o) existing.push_back(o);
    }

    int colored = 0, placed = 0;

    for (auto* obj : existing) {
        int id = obj->m_objectID;
        auto pos = obj->getPosition();

        if (isSpike(id)) {
            forceColor(obj, t.spikeCol);
            ++colored;

            // glow halo under spike
            place(editor, GLOW_S, pos + CCPoint{0, -6}, t.glowCol, 0.85f, -4);
            place(editor, GLOW_M, pos, t.glowCol, 0.55f, -5);
            placed += 2;

            if (t.hell) {
                place(editor, FIRE_T, pos + CCPoint{0, 10}, t.glowCol, 0.6f, 2);
                place(editor, FIRE_T2, pos + CCPoint{4, 8}, t.accentCol, 0.45f, 2);
                placed += 2;
            }
        }
        else if (isSolidBlock(id)) {
            forceColor(obj, t.blockCol);
            ++colored;

            // dense glow layer (Flamewall style outline feel)
            place(editor, GLOW_L, pos, t.glowCol, 1.05f, -4);
            place(editor, GLOW_L, pos, t.accentCol, 0.7f, -5);
            placed += 2;

            // corners for depth
            place(editor, GLOW_LC, pos + CCPoint{12, 12}, t.glowCol, 0.65f, -3);
            place(editor, GLOW_S, pos + CCPoint{-10, -10}, t.accentCol, 0.5f, -3);
            placed += 2;

            // 3DL edge accents
            place(editor, DL_TOP, pos + CCPoint{0, 4}, t.accentCol, 0.75f, -1);
            ++placed;

            if (t.hell) {
                // more fire / heat
                if (((int)(pos.x / 30.f) + (int)(pos.y / 30.f)) % 3 == 0) {
                    place(editor, FIRE_L, pos + CCPoint{0, 18}, t.glowCol, 0.55f, 3);
                    place(editor, FIRE_T, pos + CCPoint{-8, 14}, t.accentCol, 0.4f, 3);
                    placed += 2;
                }
                // extra dark accent glow
                place(editor, GLOW_M, pos + CCPoint{0, -12}, ccColor3B{40, 5, 5}, 0.9f, -6);
                ++placed;
            } else {
                // non-hell: softer extra glow every other block
                if (((int)pos.x / 30) % 2 == 0) {
                    place(editor, GLOW_S, pos + CCPoint{0, 14}, t.glowCol, 0.6f, -2);
                    ++placed;
                }
            }
        }
    }

    log::info("Applied '{}' colored={} placed={}", t.name, colored, placed);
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
            label->setColor(i == g_selected
                ? (t.hell ? ccColor3B{255, 80, 50} : ccColor3B{100, 255, 150})
                : (t.hell ? ccColor3B{200, 90, 70} : ccColor3B{200, 200, 200}));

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
        std::string msg = std::string("Applied: ") + t.name + "\nColors + dense glow deco.";
        if (t.hell) msg = std::string("<cr>") + t.name + "</c>\nHell glow + fire layers added.";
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
            this, menu_selector(MyEditorUI::onAutoDeco)
        );
        autoDecoBtn->setScale(0.85f);

        auto selectBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("All", "bigFont.fnt", "GJ_button_02.png", 0.35f),
            this, menu_selector(MyEditorUI::onSelectAll)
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