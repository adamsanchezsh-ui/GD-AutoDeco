#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include "AutoDeco.hpp"
#include "MenuLayer.hpp"

using namespace geode::prelude;

// Add AutoDeco button to EditorUI
class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;

        // Create AutoDeco button
        auto btn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AutoDeco", "bigFont.fnt", "GJ_button_01.png", 0.6f),
            this,
            menu_selector(MyEditorUI::onAutoDeco)
        );

        // Position it nicely (top right area)
        auto menu = this->getChildByID("toolbar-toggles-menu");
        if (menu) {
            menu->addChild(btn);
            menu->updateLayout();
        } else {
            // Fallback menu
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setID("autodeco-menu");
            fallbackMenu->setPosition({CCDirector::get()->getWinSize().width - 60, CCDirector::get()->getWinSize().height - 40});
            fallbackMenu->addChild(btn);
            this->addChild(fallbackMenu);
        }

        return true;
    }

    void onAutoDeco(CCObject*) {
        AutoDecoMenu::create()->show();
    }
};

$on_mod(Loaded) {
    log::info("AutoDeco loaded successfully!");
}