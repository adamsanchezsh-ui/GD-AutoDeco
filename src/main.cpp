#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include "AutoDeco.hpp"
#include "MenuLayer.hpp"

using namespace geode::prelude;

class $modify(MyEditorUI, EditorUI) {
    bool init(LevelEditorLayer* lel) {
        if (!EditorUI::init(lel)) return false;

        auto winSize = CCDirector::get()->getWinSize();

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

        auto menu = this->getChildByID("toolbar-toggles-menu");
        if (menu) {
            menu->addChild(autoDecoBtn);
            menu->addChild(selectAllBtn);
            menu->updateLayout();
        } else {
            auto fallbackMenu = CCMenu::create();
            fallbackMenu->setID("autodeco-menu");
            fallbackMenu->setPosition({winSize.width - 70.f, winSize.height - 50.f});
            autoDecoBtn->setPosition({0.f, 20.f});
            selectAllBtn->setPosition({0.f, -20.f});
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
        this->selectAll();
    }
};

$on_mod(Loaded) {
    log::info("AutoDeco loaded!");
}