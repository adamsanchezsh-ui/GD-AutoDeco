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

    // Bigger background for more templates
    auto bg = CCScale9Sprite::create("GJ_square01.png");
    bg->setContentSize({400, 320});
    bg->setPosition(winSize / 2);
    m_mainLayer->addChild(bg);

    // Title
    auto title = CCLabelBMFont::create("AutoDeco", "bigFont.fnt");
    title->setScale(0.72f);
    title->setPosition({winSize.width / 2, winSize.height / 2 + 130});
    m_mainLayer->addChild(title);

    // Subtitle
    auto subtitle = CCLabelBMFont::create("Select a template", "chatFont.fnt");
    subtitle->setScale(0.55f);
    subtitle->setColor({180, 180, 180});
    subtitle->setPosition({winSize.width / 2, winSize.height / 2 + 105});
    m_mainLayer->addChild(subtitle);

    setupMenu();

    // Apply button
    auto applyBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Apply Deco", "bigFont.fnt", "GJ_button_01.png", 0.7f),
        this,
        menu_selector(AutoDecoMenu::onApply)
    );
    applyBtn->setPosition({winSize.width / 2 - 90, winSize.height / 2 - 125});

    // Close button
    auto closeBtn = CCMenuItemSpriteExtra::create(
        ButtonSprite::create("Close", "bigFont.fnt", "GJ_button_06.png", 0.7f),
        this,
        menu_selector(AutoDecoMenu::onClose)
    );
    closeBtn->setPosition({winSize.width / 2 + 90, winSize.height / 2 - 125});

    auto bottomMenu = CCMenu::create();
    bottomMenu->setPosition({0, 0});
    bottomMenu->addChild(applyBtn);
    bottomMenu->addChild(closeBtn);
    m_mainLayer->addChild(bottomMenu);

    this->setTouchEnabled(true);
    this->setKeypadEnabled(true);

    return true;
}

void AutoDecoMenu::setupMenu() {
    auto winSize = CCDirector::get()->getWinSize();

    m_templateMenu = CCMenu::create();
    m_templateMenu->setPosition({0, 0});

    float startY = winSize.height / 2 + 70;
    float spacing = 28.f;

    for (size_t i = 0; i < m_templates.size(); ++i) {
        auto& tmpl = m_templates[i];

        std::string displayName = tmpl.name;

        // Special highlight for Gluttony template
        if (tmpl.isHellTheme) {
            displayName = ">> " + displayName + " <<";
        }

        auto label = CCLabelBMFont::create(displayName.c_str(), "bigFont.fnt");
        label->setScale(0.42f);

        auto btn = CCMenuItemSpriteExtra::create(
            label,
            this,
            menu_selector(AutoDecoMenu::onTemplateSelect)
        );
        btn->setTag(static_cast<int>(i));
        btn->setPosition({winSize.width / 2, startY - i * spacing});

        if (static_cast<int>(i) == m_selectedIndex) {
            if (tmpl.isHellTheme) {
                label->setColor({255, 80, 50}); // hell red
            } else {
                label->setColor({100, 255, 150});
            }
        } else {
            if (tmpl.isHellTheme) {
                label->setColor({200, 90, 70});
            } else {
                label->setColor({220, 220, 220});
            }
        }

        m_templateMenu->addChild(btn);
    }

    m_mainLayer->addChild(m_templateMenu);
}

void AutoDecoMenu::onTemplateSelect(CCObject* sender) {
    auto btn = static_cast<CCMenuItemSpriteExtra*>(sender);
    m_selectedIndex = btn->getTag();

    // Update colors
    for (auto child : CCArrayExt<CCNode*>(m_templateMenu->getChildren())) {
        if (auto item = typeinfo_cast<CCMenuItemSpriteExtra*>(child)) {
            if (auto label = typeinfo_cast<CCLabelBMFont*>(item->getNormalImage())) {
                int tag = item->getTag();
                bool isHell = (tag < static_cast<int>(m_templates.size()) && m_templates[tag].isHellTheme);

                if (tag == m_selectedIndex) {
                    label->setColor(isHell ? ccColor3B{255, 80, 50} : ccColor3B{100, 255, 150});
                } else {
                    label->setColor(isHell ? ccColor3B{200, 90, 70} : ccColor3B{220, 220, 220});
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

    if (m_selectedIndex < 0 || m_selectedIndex >= static_cast<int>(m_templates.size())) {
        return;
    }

    const auto& tmpl = m_templates[m_selectedIndex];
    AutoDeco::applyTemplate(editor, tmpl);

    this->keyBackClicked();

    std::string msg = "Template <cy>" + tmpl.name + "</c> applied!";
    if (tmpl.isHellTheme) {
        msg = "<cr>Locked In Gluttony</c> theme applied.\nGate opens... welcome to Hell.";
    }

    FLAlertLayer::create("AutoDeco", msg, "Nice")->show();
}

void AutoDecoMenu::onClose(CCObject*) {
    this->keyBackClicked();
}