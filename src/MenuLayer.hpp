#pragma once
#include <Geode/Geode.hpp>
#include "AutoDeco.hpp"

using namespace geode::prelude;

class AutoDecoMenu : public FLAlertLayer {
protected:
    CCMenu* m_templateMenu = nullptr;
    int m_selectedIndex = 0;
    std::vector<DecoTemplate> m_templates;

    // Customization
    int m_customBG = 10;
    int m_customGround = 5;

    bool init() override;
    void setupMenu();
    void onTemplateSelect(CCObject* sender);
    void onApply(CCObject*);
    void onClose(CCObject*);
    void onCustomBG(CCObject*);
    void onNextBG(CCObject*);
    void onPrevBG(CCObject*);

public:
    static AutoDecoMenu* create();
};