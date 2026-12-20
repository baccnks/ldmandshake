#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(AutoPerfPlayLayer, PlayLayer) {
    bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
        auto gm = GameManager::get();
        auto mod = Mod::get();

        // "0042" = Low Detail Mode, "0172" = Disable Shake
        // Se activan ANTES de crear el nivel para que se apliquen desde el inicio.
        if (mod->getSettingValue<bool>("low-detail")) {
            gm->setGameVariable("0042", true);
        }
        if (mod->getSettingValue<bool>("disable-shake")) {
            gm->setGameVariable("0172", true);
        }

        return PlayLayer::init(level, useReplay, dontCreateObjects);
    }
};
