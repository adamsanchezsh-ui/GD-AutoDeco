#pragma once
#include <Geode/Geode.hpp>
#include <string>
#include <vector>

using namespace geode::prelude;

struct DecoTemplate {
    std::string name;
    std::string description;
    int backgroundID;
    int groundID;
    ccColor3B spikeColor;
    ccColor3B blockColor;
    ccColor3B accentColor;
    bool useGlow;
    float intensity;
    bool isHellTheme;
};

class AutoDeco {
public:
    static std::vector<DecoTemplate> getTemplates();
    static void applyTemplate(LevelEditorLayer* editor, DecoTemplate const& tmpl);
    static void applyBackground(LevelEditorLayer* editor, int bgID, int groundID);
    static void setBackground(LevelEditorLayer* editor, int bgID, int groundID);
};