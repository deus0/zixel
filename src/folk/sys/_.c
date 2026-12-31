#include "arrive.c"
#include "stroll.c"
#include "talk.c"

static void zox_systems_folk(ecs* world) {
    zox_filter(pictures_waiting, [none] core.Generate, [none] textures.Texture, [none] nodes.NodeGraphLinker);
    zox_system_ctx_1(
        folk_arrive_system,
        zoxp_spawn,
        pictures_waiting,
        [out] zoxgame.FolkArrived,
        [none] realms.Realm
    );
    zox_system(
        folk_stroll_system,
        zoxp_contacts,
        [in] core.Seed,
        [in] zoxgame.FolkGround,
        [in] core.ByteValue,
        [in] transforms2.Position2,
        [in] physics2.Velocity2D,
        [out] physics2.Acceleration2D,
        [out] rendering2.FlipX,
        [none] zoxgame.Folk
    );
    zox_system_1(
        folk_talk_system,
        zoxp_spawn,
        [in] players.PlayerState,
        [none] players.Player2
    );
}
