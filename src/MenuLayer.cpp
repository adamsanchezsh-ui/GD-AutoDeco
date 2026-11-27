#include "MenuLayer.hpp"
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/EditorUI.hpp>

using namespace geode::prelude;

AutoDecoMenu* AutoDecoMenu::create() {
    auto ret = new AutoDecoMenu();
    if (ret && ret->init()) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool AutoDecoMenu::init() {
    if (!FLAlertLayer::init(150)) return false;

    m_templates = AutoDeco::getTemplates();
    auto winSize = CCDirector::get()->getWinSize();

    auto bg = CCScale9Sprite::create("GJ_square01.png");
    bg->setContentSize({420, 340});
    bg->setPosition(winSize / 2);
    m_mainLayer->addChild(bg);

    auto title = CCLabelBMFont::create("AutoDeco", "bigFont.fnt");
    title->setScale(0.7f);
    title->setPosition({winSize.width / 2, winSize.height / 2 + 140});
    m_mainLayer->addChild(title);

    auto subtitle = CCLabelBMFont::create("Templates + Custom Colors & Background", "chatFont.fnt");
    subtitle->setScale(0.5f);
    subtitle->setColor({170, 170, 170});
    subtitle->setPosition({winSize.width / 2, winSize.height / 2 + 115});
    m_mainLayer->addChild(subtitle);

    setupMenu();

    // Bottom buttons
    auto applyBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Apply Template", "bigFont.fnt", "GJ_button_01.png", 0.6f),
        this, menu_selector(AutoDecoMenu::onApply)
    );
    applyBtn->setPosition({winSize.width / 2 - 100, winSize.height / 2 - 135});

    auto closeBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Close", "bigFont.fnt", "GJ_button_06.png", 0.6f),
        this, menu_selector(AutoDecoMenu::onClose)
    );
    closeBtn->setPosition({winSize.width / 2 + 100, winSize.height / 2 - 135});

    // Background controls
    auto prevBG = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("< BG", "bigFont.fnt", "GJ_button_04.png", 0.45f),
        this, menu_selector(AutoDecoMenu::onPrevBG)
    );
    prevBG->setPosition({winSize.width / 2 - 130, winSize.height / 2 - 95});

    auto nextBG = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("BG >", "bigFont.fnt", "GJ_button_04.png", 0.45f),
        this, menu_selector(AutoDecoMenu::onNextBG)
    );
    nextBG->setPosition({winSize.width / 2 + 130, winSize.height / 2 - 95});

    auto applyBG = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Apply BG Only", "bigFont.fnt", "GJ_button_05.png", 0.5f),
        this, menu_selector(AutoDecoMenu::onCustomBG)
    );
    applyBG->setPosition({winSize.width / 2, winSize.height / 2 - 95});

    auto bottomMenu = CCMenu::create();
    bottomMenu->setPosition({0, 0});
    bottomMenu->addChild(applyBtn);
    bottomMenu->addChild(closeBtn);
    bottomMenu->addChild(prevBG);
    bottomMenu->addChild(nextBG);
    bottomMenu->addChild(applyBG);
    m_mainLayer->addChild(bottomMenu);

    this->setTouchEnabled(true);
    this->setKeypadEnabled(true);
    return true;
}

void AutoDecoMenu::setupMenu() {
    auto winSize = CCDirector::get()->getWinSize();

    m_templateMenu = CCMenu::create();
    m_templateMenu->setPosition({0, 0});

    float startY = winSize.height / 2 + 80;
    float spacing = 26.f;

    for (size_t i = 0; i < m_templates.size(); ++i) {
        auto& tmpl = m_templates[i];
        std::string name = tmpl.name;

        if (tmpl.isHellTheme) name = "> " + name + " <";

        auto label = CCLabelBMFont::create(name.c_str(), "bigFont.fnt");
        label->setScale(0.40f);

        auto btn = CCMenuItemSpriteExtra::create(label, this, menu_selector(AutoDecoMenu::onTemplateSelect));
        btn->setTag(static_cast<int>(i));
        btn->setPosition({winSize.width / 2, startY - i * spacing});

        if (static_cast<int>(i) == m_selectedIndex) {
            label->setColor(tmpl.isHellTheme ? ccColor3B{255, 70, 50} : ccColor3B{100, 255, 150});
        } else {
            label->setColor(tmpl.isHellTheme ? ccColor3B{200, 90, 70} : ccColor3B{210, 210, 210});
        }

        m_templateMenu->addChild(btn);
    }

    m_mainLayer->addChild(m_templateMenu);
}

void AutoDecoMenu::onTemplateSelect(CCObject* sender) {
    auto btn = static_cast<CCMenuItemSpriteExtra*>(sender);
    m_selectedIndex = btn->getTag();

    for (auto child : CCArrayExt<CCNode*>(m_templateMenu->getChildren())) {
        if (auto item = typeinfo_cast<CCMenuItemSpriteExtra*>(child)) {
            if (auto label = typeinfo_cast<CCLabelBMFont*>(item->getNormalImage())) {
                int tag = item->getTag();
                bool isHell = m_templates[tag].isHellTheme;

                if (tag == m_selectedIndex) {
                    label->setColor(isHell ? ccColor3B{255, 70, 50} : ccColor3B{100, 255, 150});
                } else {
                    label->setColor(isHell ? ccColor3B{200, 90, 70} : ccColor3B{210, 210, 210});
                }
            }
        }
    }
}

void AutoDecoMenu::onApply(CCObject*) {
    auto editor = LevelEditorLayer::get();
    if (!editor) {
        FLAlertLayer::create("Error", "You must be in the level editor!", "OK")->show();
        return;
    }

    const auto& tmpl = m_templates[m_selectedIndex];
    AutoDeco::applyTemplate(editor, tmpl);

    this->keyBackClicked();

    std::string msg = "Template <cy>" + tmpl.name + "</c> applied!";
    if (tmpl.isHellTheme) {
        msg = "<cr>" + tmpl.name + "</c> applied.\nGate opens... welcome to Hell.";
    }
    FLAlertLayer::create("AutoDeco", msg, "Nice")->show();
}

void AutoDecoMenu::onCustomBG(CCObject*) {
    auto editor = LevelEditorLayer::get();
    if (!editor) return;

    AutoDeco::setBackground(editor, m_customBG, m_customGround);
    FLAlertLayer::create("Background", "Background applied!", "OK")->show();
}

void AutoDecoMenu::onNextBG(CCObject*) {
    m_customBG = (m_customBG % 20) + 1;
    m_customGround = (m_customGround % 15) + 1;
}

void AutoDecoMenu::onPrevBG(CCObject*) {
    m_customBG = m_customBG <= 1 ? 20 : m_customBG - 1;
    m_customGround = m_customGround <= 1 ? 15 : m_customGround - 1;
}

void AutoDecoMenu::onClose(CCObject*) {
    this->keyBackClicked();
}