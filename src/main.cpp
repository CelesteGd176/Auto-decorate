#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class $modify(AutoDecoEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        if (auto menu = this->getChildByID("editor-buttons-menu")) {
            auto spr = ButtonSprite::create("Auto Deco", "goldFont.fnt", "GJ_button_01.png", 0.6f);
            auto btn = CCMenuItemSpriteExtra::create(
                spr, this, menu_selector(AutoDecoEditorUI::onAutoDeco)
            );
            btn->setID("auto-deco-button"_spr);
            menu->addChild(btn);
            menu->updateLayout();
        }

        return true;
    }

    void onAutoDeco(CCObject*) {
        auto selected = this->getSelectedObjects();
        if (!selected || selected->count() == 0) {
            FLAlertLayer::create("Auto Decorate", "Select at least one block first!", "OK")->show();
            return;
        }

        auto newDeco = CCArray::create();

        for (auto obj : CCArrayExt<GameObject*>(selected)) {
            auto pos = obj->getPosition();

            // Object ID 1011 is a standard glow block; swap IDs or add multiple layers here
            if (auto deco = m_editorLayer->createObject(1011, pos, false)) {
                deco->setRotation(obj->getRotation());
                deco->setScaleX(obj->getScaleX());
                deco->setScaleY(obj->getScaleY());
                deco->m_zOrder = obj->m_zOrder + 1;
                newDeco->addObject(deco);
            }
        }

        if (newDeco->count() > 0) {
            this->deselectAll();
            this->selectObjects(newDeco, true);
            this->updateButtons();
        }
    }
};
