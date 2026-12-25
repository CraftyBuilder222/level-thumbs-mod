#pragma once
#include <Geode/Geode.hpp>
#include <optional>
#include <string_view>

// TODO: сверить актуальный путь заголовка eclipse.eclipse-menu в /src/build-ios/geode-deps/eclipse.eclipse-menu
namespace compat {
    struct EclipseToggler {
        struct EclipseSetting {
            geode::ZStringView id;
            bool wasEnabled = false;

            explicit EclipseSetting(geode::ZStringView id) : id(id) {}
            ~EclipseSetting() = default;
        };

        EclipseSetting solidWaveTrail{"player.solidwavetrail"};
        EclipseSetting noVehicleParticles{"player.novehicleparticles"};
        EclipseSetting noTrail{"player.notrail"};
        EclipseSetting alwaysTrail{"player.alwaystrail"};
        EclipseSetting noWaveTrailBehind{"player.nowavetrailbehind"};
        EclipseSetting noShader{"level.noshader"};
        EclipseSetting noParticles{"level.noparticles"};
    };

    inline geode::Result<std::optional<EclipseToggler>> getEclipse() {
        return geode::Ok(std::nullopt);
    }
}
