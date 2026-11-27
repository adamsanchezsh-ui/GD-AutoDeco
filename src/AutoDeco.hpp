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
    static void applyTemplate(LevelEditorLayer* editor, const DecoTemplate& tmpl);
    static void applyBackground(LevelEditorLayer* editor, int bgID, int groundID);
    static void adjustSpikes(LevelEditorLayer* editor, const DecoTemplate& tmpl);
    static void applyBlockColors(LevelEditorLayer* editor, const DecoTemplate& tmpl);
    static void applyAccentColors(LevelEditorLayer* editor, const DecoTemplate& tmpl);
    static void applyHellThemeExtras(LevelEditorLayer* editor, const DecoTemplate& tmpl);
    static void refreshEditor(LevelEditorLayer* editor);

    // Custom color / background support
    static void applyCustomColors(LevelEditorLayer* editor, ccColor3B spike, ccColor3B block, ccColor3B accent);
    static void setBackground(LevelEditorLayer* editor, int bgID, int groundID);
};