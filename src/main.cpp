#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include "AutoDeco.hpp"
#include "MenuLayer.hpp"

using namespace geode::prelude;

// Add AutoDeco + Select All buttons to EditorUI
class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;

        auto winSize = CCDirector::get()->getWinSize();

        // ===== AutoDeco button =====
        auto autoDecoBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("AutoDeco", "bigFont.fnt", "GJ_button_01.png", 0.55f),
            this,
            menu_selector(MyEditorUI::onAutoDeco)
        );

        // ===== Select All button =====
        auto selectAllBtn = CCMenuItemSpriteExtra::create(
            ButtonSprite::create("Select All", "bigFont.fnt", "GJ_button_02.png", 0.55f),
            this,
            menu_selector(MyEditorUI::onSelectAll)
        );

        // Try to put both into the toolbar menu
        auto menu = this->getChildByID("toolbar-toggles-menu");
        if (menu) {
            menu->addChild(autoDecoBtn);
            menu->addChild(selectAllBtn);
            menu->updateLayout();
        } else {
            // Fallback menu (top right)
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setID("autodeco-menu");
            fallbackMenu->setPosition({winSize.width - 70, winSize.height - 50});
            
            autoDecoBtn->setPosition({0, 20});
            selectAllBtn->setPosition({0, -20});
            
            fallbackMenu->addChild(autoDecoBtn);
            fallbackMenu->addChild(selectAllBtn);
            this->addChild(fallbackMenu);
        }

        return true;
    }

    void onAutoDeco(CCObject*) {
        AutoDecoMenu::create()->show();
    }

    void onSelectAll(CCObject*) {
        // Select every object in the editor
        this->selectAll();
    }
};

$on_mod(Loaded) {
    log::info("AutoDeco loaded successfully!");
}