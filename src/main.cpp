#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <alphalaneous.editortab_api/API.hpp>

using namespace geode::prelude;

class $modify(HalfBlockTabEditorUI, EditorUI) {
    static void onModify(auto& self) {
        (void)self.setHookPriorityPost("EditorUI::init", Priority::Late);
    }

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) {
            return false;
        }

        auto* buildMode = alpha::editor_tabs::getMode(alpha::editor_tabs::Build);
        if (!buildMode) {
            return true;
        }

        constexpr int slabIds[] = {
            1903, 1904, 1905, 1910, 1911, // Colorable slabs and quarter blocks
            40, 369, 370, 195, 196        // Original black versions
        };

        auto* buttons = CCArray::create();
        for (int id : slabIds) {
            if (auto* button = getCreateBtn(id, 4)) {
                buttons->addObject(button);
            }
        }

        auto* icon = CCLabelBMFont::create("1/2", "bigFont.fnt");
        icon->setScale(.5f);

        auto* tab = alpha::editor_tabs::EditorTab::create(buttons, 0, true);
        buildMode->createTab("classic-half-blocks"_spr, tab, icon);
        return true;
    }
};
