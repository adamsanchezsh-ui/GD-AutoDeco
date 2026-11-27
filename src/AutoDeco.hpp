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
    bool useGlow;
    float intensity;
};

class AutoDeco {
public:
    static std::vector<DecoTemplate> getTemplates();
    static void applyTemplate(LevelEditorLayer* editor, const DecoTemplate& tmpl);
    static void applyBackground(LevelEditorLayer* editor, int bgID, int groundID);
    static void adjustSpikes(LevelEditorLayer* editor, const DecoTemplate& tmpl);
    static void applyBlockColors(LevelEditorLayer* editor, const DecoTemplate& tmpl);
};