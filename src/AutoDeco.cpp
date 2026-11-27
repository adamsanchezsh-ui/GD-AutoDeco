#include "AutoDeco.hpp"
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/EditorUI.hpp>

using namespace geode::prelude;

std::vector<DecoTemplate> AutoDeco::getTemplates() {
    return {
        {
            "Modern Clean",
            "Clean modern look with soft colors",
            13,  // BG
            7,   // Ground
            {180, 200, 255}, // Spike color
            {100, 140, 200}, // Block color
            true,
            0.7f
        },
        {
            "Classic 1.9",
            "Old school Geometry Dash style",
            1,
            1,
            {255, 100, 100},
            {150, 80, 80},
            false,
            0.5f
        },
        {
            "Neon Glow",
            "Bright neon colors with strong glow",
            18,
            12,
            {0, 255, 200},
            {255, 0, 150},
            true,
            1.0f
        },
        {
            "Minimal Dark",
            "Dark and minimal atmosphere",
            10,
            5,
            {80, 80, 100},
            {40, 40, 50},
            false,
            0.4f
        },
        {
            "Atmospheric",
            "Moody atmospheric style",
            15,
            9,
            {200, 150, 255},
            {80, 60, 120},
            true,
            0.8f
        }
    };
}

void AutoDeco::applyBackground(LevelEditorLayer* editor, int bgID, int groundID) {
    if (!editor) return;

    // Set background and ground
    editor->m_levelSettings->m_backgroundID = bgID;
    editor->m_levelSettings->m_groundID = groundID;

    // Force update
    if (editor->m_backgroundSprite) {
        // Trigger visual update if possible
    }

    log::info("Applied background {} and ground {}", bgID, groundID);
}

void AutoDeco::adjustSpikes(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor) return;

    // Get all objects
    auto objects = editor->m_objects;
    if (!objects) return;

    int count = 0;
    for (auto obj : CCArrayExt<GameObject*>(objects)) {
        if (!obj) continue;

        // Check if it's a spike (common spike IDs: 8, 39, 103, etc.)
        int id = obj->m_objectID;
        bool isSpike = (id == 8 || id == 39 || id == 103 || id == 392 || id == 393 || id == 394);

        if (isSpike) {
            // Change color
            obj->setColor(tmpl.spikeColor);
            
            // Optional: add glow if template wants it
            if (tmpl.useGlow) {
                // Basic glow support (depends on object)
            }
            count++;
        }
    }

    log::info("Adjusted {} spikes", count);
}

void AutoDeco::applyBlockColors(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor) return;

    auto objects = editor->m_objects;
    if (!objects) return;

    int count = 0;
    for (auto obj : CCArrayExt<GameObject*>(objects)) {
        if (!obj) continue;

        int id = obj->m_objectID;
        // Common solid blocks
        bool isBlock = (id == 1 || id == 2 || id == 3 || id == 4 || id == 5 || id == 6 || id == 7);

        if (isBlock) {
            obj->setColor(tmpl.blockColor);
            count++;
        }
    }

    log::info("Recolored {} blocks", count);
}

void AutoDeco::applyTemplate(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor) return;

    log::info("Applying template: {}", tmpl.name);

    applyBackground(editor, tmpl.backgroundID, tmpl.groundID);
    adjustSpikes(editor, tmpl);
    applyBlockColors(editor, tmpl);

    // Optional: refresh editor view
    if (auto ui = editor->m_editorUI) {
        // ui->updateButtons(); // if needed
    }

    log::info("Template '{}' applied successfully!", tmpl.name);
}