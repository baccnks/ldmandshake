#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelInfoLayer.hpp>

using namespace geode::prelude;

static void applyLevelOptions(GJGameLevel* level) {
    if (!level) return;
    auto mod = Mod::get();
    if (mod->getSettingValue<bool>("low-detail")) {
        level->m_lowDetailModeToggled = true;
    }
    if (mod->getSettingValue<bool>("disable-shake")) {
        level->m_disableShakeToggled = true;
    }
}

// Al abrir la pantalla del nivel: así los checkboxes ya salen marcados
class $modify(AutoPerfLevelInfo, LevelInfoLayer) {
    bool init(GJGameLevel* level, bool challenge) {
        applyLevelOptions(level);
        return LevelInfoLayer::init(level, challenge);
    }
};

// Al empezar a jugar: por si entras al nivel sin pasar por esa pantalla
class $modify(AutoPerfPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool dontCreateObjects) {
        applyLevelOptions(level);
        return PlayLayer::init(level, dontCreateObjects);
    }
};
