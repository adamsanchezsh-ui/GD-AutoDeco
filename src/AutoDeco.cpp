#include "AutoDeco.hpp"
#include <Geode/binding/GameObject.hpp>
#include <Geode/binding/LevelEditorLayer.hpp>
#include <Geode/binding/EditorUI.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>

using namespace geode::prelude;

std::vector<DecoTemplate> AutoDeco::getTemplates() {
    return {
        {
            "Modern Clean",
            "Clean modern look with soft colors",
            13, 7,
            {180, 200, 255}, // spikes
            {100, 140, 200}, // blocks
            {220, 240, 255}, // accent
            true, 0.7f, false
        },
        {
            "Classic 1.9",
            "Old school Geometry Dash style",
            1, 1,
            {255, 100, 100},
            {150, 80, 80},
            {255, 150, 100},
            false, 0.5f, false
        },
        {
            "Neon Glow",
            "Bright neon colors with strong glow",
            18, 12,
            {0, 255, 200},
            {255, 0, 150},
            {0, 255, 255},
            true, 1.0f, false
        },
        {
            "Minimal Dark",
            "Dark and minimal atmosphere",
            10, 5,
            {80, 80, 100},
            {40, 40, 50},
            {120, 120, 140},
            false, 0.4f, false
        },
        {
            "Atmospheric",
            "Moody atmospheric style",
            15, 9,
            {200, 150, 255},
            {80, 60, 120},
            {180, 140, 255},
            true, 0.8f, false
        },
        // ===== NEW: Locked In Gluttony =====
        {
            "Locked In Gluttony",
            "Hell theme - Gate at the start, then descent into Hell. Dark reds, fire, demonic spikes.",
            10,          // dark / hellish background
            5,           // dark ground
            {220, 40, 30},   // blood red spikes
            {90, 25, 20},    // dark crimson blocks
            {255, 90, 20},   // fire / lava accent
            true,
            0.95f,
            true             // isHellTheme
        }
    };
}

void AutoDeco::applyBackground(LevelEditorLayer* editor, int bgID, int groundID) {
    if (!editor || !editor->m_levelSettings) return;

    editor->m_levelSettings->m_backgroundID = bgID;
    editor->m_levelSettings->m_groundID = groundID;

    // Try to force visual update
    if (editor->m_backgroundSprite) {
        // In newer Geode we can call update methods if available
    }

    log::info("Applied background {} and ground {}", bgID, groundID);
}

void AutoDeco::adjustSpikes(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor) return;

    auto objects = editor->m_objects;
    if (!objects) return;

    // Expanded spike IDs (common + more)
    static const std::vector<int> spikeIDs = {
        8, 39, 103, 392, 393, 394, 395, 396, 397, 398,
        458, 459, 460, 461, 462, 463, 464, 465,
        1011, 1012, 1013, // more modern spikes
        1755, 1756, 1757  // etc.
    };

    int count = 0;
    for (auto obj : CCArrayExt<GameObject*>(objects)) {
        if (!obj) continue;

        int id = obj->m_objectID;
        bool isSpike = std::find(spikeIDs.begin(), spikeIDs.end(), id) != spikeIDs.end();

        // Also catch any object that has "spike" in its name if possible, but ID is safer
        if (isSpike) {
            obj->setColor(tmpl.spikeColor);

            // Extra for hell theme - make spikes more aggressive looking if possible
            if (tmpl.isHellTheme) {
                // Future: could change object ID to more demonic spikes if wanted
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

    // Common solid / decorative blocks
    static const std::vector<int> blockIDs = {
        1, 2, 3, 4, 5, 6, 7, 8, // basic
        40, 41, 42, 43, 44, 45, 46, 47, // more blocks
        1339, 1340, 1341, // modern blocks
        1753, 1754
    };

    int count = 0;
    for (auto obj : CCArrayExt<GameObject*>(objects)) {
        if (!obj) continue;

        int id = obj->m_objectID;
        bool isBlock = std::find(blockIDs.begin(), blockIDs.end(), id) != blockIDs.end();

        if (isBlock) {
            obj->setColor(tmpl.blockColor);
            count++;
        }
    }

    log::info("Recolored {} blocks", count);
}

void AutoDeco::applyHellThemeExtras(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor || !tmpl.isHellTheme) return;

    auto objects = editor->m_objects;
    if (!objects) return;

    // Special handling for gluttony / hell theme
    // - Color any lava / fire related objects
    // - Make certain objects more intense

    int extraCount = 0;
    for (auto obj : CCArrayExt<GameObject*>(objects)) {
        if (!obj) continue;

        int id = obj->m_objectID;

        // Example: color some decorative objects with fire accent
        // (you can expand these IDs later)
        if (id == 918 || id == 919 || id == 920 || // example fire/lava objects
            id == 105 || id == 106) {
            obj->setColor(tmpl.accentColor);
            extraCount++;
        }
    }

    log::info("Applied {} hell theme extras", extraCount);
}

void AutoDeco::refreshEditor(LevelEditorLayer* editor) {
    if (!editor) return;

    // Force some updates so the player sees the changes immediately
    if (auto ui = editor->m_editorUI) {
        // Common ways to refresh in Geode mods
        // ui->updateObjectInfoLabel(); // if available
    }

    // Mark level as modified
    if (editor->m_level) {
        // editor->m_level->m_isVerified = false; // optional
    }
}

void AutoDeco::applyTemplate(LevelEditorLayer* editor, const DecoTemplate& tmpl) {
    if (!editor) return;

    log::info("Applying template: {}", tmpl.name);

    applyBackground(editor, tmpl.backgroundID, tmpl.groundID);
    adjustSpikes(editor, tmpl);
    applyBlockColors(editor, tmpl);

    if (tmpl.isHellTheme) {
        applyHellThemeExtras(editor, tmpl);
    }

    refreshEditor(editor);

    log::info("Template '{}' applied successfully!", tmpl.name);
}