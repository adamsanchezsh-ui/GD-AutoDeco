#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "AutoDeco.hpp"
#include "MenuLayer.hpp"

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        auto autoDecoBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AutoDeco", "bigFont.fnt", "GJ_button_01.png", 0.55f),
            this,
            menu_selector(MyEditorUI::onAutoDeco)
        );

        auto selectAllBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Select All", "bigFont.fnt", "GJ_button_02.png", 0.55f),
            this,
            menu_selector(MyEditorUI::onSelectAll)
        );

        // Fallback menu - always works
        auto menu = CCMenu::create();
        menu->setID("autodeco-menu"_spr);
        menu->setPosition({winSize.width - 80.f, winSize.height - 60.f});

        autoDecoBtn->setPosition({0.f, 25.f});
        selectAllBtn->setPosition({0.f, -15.f});

        menu->addChild(autoDecoBtn);
        menu->addChild(selectAllBtn);
        this->addChild(menu);

        return true;
    }

    void onAutoDeco(CCObject*) {
        AutoDecoMenu::create()->show();
    }

    void onSelectAll(CCObject*) {
        // Safe select all
        if (auto editor = LevelEditorLayer::get()) {
            if (auto objects = editor->m_objects) {
                this->deselectAll();
                for (auto obj : CCArrayExt<GameObject*>(objects)) {
                    if (obj) {
                        this->selectObject(obj, false);
                    }
                }
            }
        }
    }
};

$on_mod(Loaded) {
    log::info("AutoDeco loaded successfully");
}