#include "AutoDeco.hpp"
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <algorithm>

using namespace geode::prelude;

std::vector<DecoTemplate> AutoDeco::getTemplates() {
    return {
        {"Modern Clean", "Clean modern look", 13, 7, {170,200,255}, {90,130,190}, {210,230,255}, true, 0.75f, false},
        {"Classic 1.9", "Old school GD", 1, 1, {255,90,90}, {160,70,70}, {255,160,100}, false, 0.55f, false},
        {"Neon Glow", "Strong neon", 18, 12, {0,255,210}, {255,20,140}, {80,255,255}, true, 1.0f, false},
        {"Minimal Dark", "Very dark minimal", 10, 5, {95,95,115}, {35,35,45}, {140,140,160}, false, 0.4f, false},
        {"Atmospheric", "Moody purple", 15, 9, {190,140,255}, {70,50,110}, {170,130,255}, true, 0.85f, false},
        {"Locked In Gluttony", "Hell theme - Gate then Hell", 10, 5, {230,35,30}, {85,20,18}, {255,95,25}, true, 0.95f, true},
        {"Infernal", "Deep hell", 10, 5, {255,50,40}, {50,12,12}, {255,70,20}, true, 1.0f, true},
        {"Frozen Hell", "Cold + blood", 14, 8, {180,220,255}, {40,50,70}, {255,80,80}, true, 0.8f, false}
    };
}

void AutoDeco::applyBackground(LevelEditorLayer* editor, int bgID, int groundID) {
    if (!editor || !editor->m_levelSettings) return;
    editor->m_levelSettings->m_backgroundID = bgID;
    editor->m_levelSettings->m_groundID = groundID;
    log::info("BG {} | Ground {}", bgID, groundID);
}

void AutoDeco::adjustSpikes(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor || !editor->m_objects) return;

    static const std::vector<int> spikeIDs = {
        8, 39, 103, 392, 393, 394, 395, 396, 397, 398,
        458, 459, 460, 461, 462, 463, 464, 465,
        1011, 1012, 1013
    };

    int count = 0;
    for (auto* obj : CCArrayExt<GameObject*>(editor->m_objects)) {
        if (!obj) continue;
        if (std::find(spikeIDs.begin(), spikeIDs.end(), obj->m_objectID) != spikeIDs.end()) {
            obj->setColor(tmpl.spikeColor);
            ++count;
        }
    }
    log::info("Colored {} spikes", count);
}

void AutoDeco::applyBlockColors(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor || !editor->m_objects) return;

    static const std::vector<int> blockIDs = {
        1, 2, 3, 4, 5, 6, 7, 40, 41, 42, 43, 44, 45, 46, 47
    };

    int count = 0;
    for (auto* obj : CCArrayExt<GameObject*>(editor->m_objects)) {
        if (!obj) continue;
        if (std::find(blockIDs.begin(), blockIDs.end(), obj->m_objectID) != blockIDs.end()) {
            obj->setColor(tmpl.blockColor);
            ++count;
        }
    }
    log::info("Colored {} blocks", count);
}

void AutoDeco::applyAccentColors(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor || !editor->m_objects) return;

    static const std::vector<int> accentIDs = {918, 919, 920, 105, 106, 107, 108};

    int count = 0;
    for (auto* obj : CCArrayExt<GameObject*>(editor->m_objects)) {
        if (!obj) continue;
        if (std::find(accentIDs.begin(), accentIDs.end(), obj->m_objectID) != accentIDs.end()) {
            obj->setColor(tmpl.accentColor);
            ++count;
        }
    }
    log::info("Colored {} accents", count);
}

void AutoDeco::applyHellThemeExtras(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!tmpl.isHellTheme) return;
    applyAccentColors(editor, tmpl);
}

void AutoDeco::refreshEditor(LevelEditorLayer* editor) {}

void AutoDeco::applyTemplate(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor) return;
    log::info("Applying: {}", tmpl.name);
    applyBackground(editor, tmpl.backgroundID, tmpl.groundID);
    adjustSpikes(editor, tmpl);
    applyBlockColors(editor, tmpl);
    applyAccentColors(editor, tmpl);
    if (tmpl.isHellTheme) applyHellThemeExtras(editor, tmpl);
    refreshEditor(editor);
}

void AutoDeco::applyCustomColors(LevelEditorLayer* editor, ccColor3B spike, ccColor3B block, ccColor3B accent) {
    if (!editor) return;
    DecoTemplate custom;
    custom.spikeColor = spike;
    custom.blockColor = block;
    custom.accentColor = accent;
    custom.isHellTheme = false;
    adjustSpikes(editor, custom);
    applyBlockColors(editor, custom);
    applyAccentColors(editor, custom);
}

void AutoDeco::setBackground(LevelEditorLayer* editor, int bgID, int groundID) {
    applyBackground(editor, bgID, groundID);
}