#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

void hideMatchingNodes(CCNode* root, std::vector<std::string> const& targets) {
    if (!root) return;

    for (auto* child : CCArrayExt<CCNode*>(root->getChildren())) {
        std::string id = child->getID();
        for (auto const& target : targets) {
            if (id.find(target) != std::string::npos) {
                child->setVisible(false);
            }
        }
        if (child->getChildrenCount() > 0) {
            hideMatchingNodes(child, targets);
        }
    }
}

class $modify(CleanPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

        if (Mod::get()->getSettingValue<bool>("hide-death-markers")) {
            GameManager::sharedState()->setIntGameVariable("0175", 0);
        }
        return true;
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);

        if (Mod::get()->getSettingValue<bool>("hide-death-markers")) {
            hideMatchingNodes(m_objectLayer, {
                "death-marker",
                "DeathMarker"
            });
        }
    }
};

class $modify(CleanPauseLayer, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        if (Mod::get()->getSettingValue<bool>("clean-pause-ui")) {
            hideMatchingNodes(this, {
                "death-marker",
                "death-tracker",
                "pause-comments",
                "pause-quests",
                "pause-coins",
                "hide-pause"
            });
        }
    }
};

class $modify(CleanMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;

        if (Mod::get()->getSettingValue<bool>("clean-main-menu")) {
            if (auto* newsBtn = this->getChildByIDRecursive("news-button")) {
                newsBtn->setVisible(false);
            }
        }
        return true;
    }
};
