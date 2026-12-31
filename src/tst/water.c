// tst: zixel_water, a player dropped in a valley's water: it splashes in and sinks slowly, jump held it swims up and leaps out
//  - the start is dry, a valley further on is full to the sea's height; no one lives in it
//  - screenshot (zixel_water.bmp)
//  - run: bash bsh/tst.sh zixel_water --game zixel
#define zixel_water_least 2         // tiles deep, no less
#define zixel_water_looks 3000      // tiles to look for one

static byte zixel_water_stage;
static double zixel_water_time;
static float zixel_water_sank, zixel_water_top = -1000;

// the column with the deepest water there is, 0 there's none that deep
static int zixel_water_find(lint seed) {
    int lowest = zixel_sea_height - zixel_water_least + 1, at = 0;
    for (int x = 1; x < zixel_water_looks; x++) {
        const int height = zixel_height_at(seed, x);
        if (height < lowest && zixel_is_wet(seed, x - 2) && zixel_is_wet(seed, x + 2)) {
            lowest = height;
            at = x;
        }
    }
    return at;
}

static byte zixel_water_ready(ecs* world) {
    const entity character = zox_get_link(world, dbg_player, CharacterLink);
    zox_tst_waiting = "the player to play";
    if (zox_getv(dbg_player, PlayerState) != zox_player_state_playing || !zox_valid(character) || !zox_has(character, LastPosition2)) {
        return 0;
    }
    const entity terrain = zox_get_link(world, character, TerrainLink);
    const lint seed = zox_getv(zox_get_parent(world, terrain), Seed);
    const float surface = (zixel_sea_height + 1) * zixel_tile_scale;
    const float2 at = zox_getv(character, Position2);
    const double time = zox_current_time - zixel_water_time;
    switch (zixel_water_stage) {
        case 0: {
            zox_tst_waiting = "the land by the water";
            const int x = zixel_water_find(seed);
            zox_tst_check(!zixel_is_wet(seed, 0) && x, "the start's wet or there's no water in [%i] tiles", zixel_water_looks);
            if (!x) {
                return 1;
            }
            const float2 over = { (x + 0.5f) * zixel_tile_scale, surface + 3 };
            zox_setv(character, Position2, over);
            zox_setv(character, LastPosition2, over);
            zox_setv(character, Velocity2D, float2_zero);
            if (!chunk2_read_world_tile(world, terrain, (int2) { x, zixel_height_at(seed, x) })) {
                return 0;
            }
            zox_tst_check(chunk2_read_world_tile(world, terrain, (int2) { x, zixel_sea_height }) == zixel_water &&
                !chunk2_read_world_tile(world, terrain, (int2) { x, zixel_sea_height + 1 }), "the valley isn't full to the sea's height");
            break;
        }
        case 1:
            zox_tst_waiting = "it to be in the water";
            if (!zox_has(character, InWater)) {
                return 0;
            }
            break;
        case 2:
            zox_tst_waiting = "it to sink";
            if (time < 0.4) {
                return 0;
            }
            zixel_water_sank = zox_getv(character, Velocity2D).y;
            zixel_play_shot("zixel_water.bmp");
            break;
        case 3:
            zox_tst_waiting = "it to leap out";
            zixel_play_hold(world, zox_key_space, 1);
            zixel_water_top = float_max(zixel_water_top, at.y);
            if (zox_has(character, InWater) || zox_getv(character, Velocity2D).y > 0) {
                return 0;
            }
            zixel_play_hold(world, zox_key_space, 0);
            break;
        case 4:
            return !zox_screenshot_request[0];
    }
    zixel_water_stage++;
    zixel_water_time = zox_current_time;
    return 0;
}

static void zixel_water_check(ecs* world) {
    (void) world;
    const float surface = (zixel_sea_height + 1) * zixel_tile_scale;
    zox_tst_check(zixel_water_sank > -3, "half a second in it still falls [%f] a second", zixel_water_sank);
    zox_tst_check(zixel_water_top > surface + zixel_tile_scale, "it leapt to [%f], the water's at [%f]", zixel_water_top, surface);
    zox_tst_check(zox_log_errors_count == zox_tst_errors_start, "errors logged");
    zox_log("[tst] [metric] sinks at [%.2f], leaps [%.2f] tiles out", zixel_water_sank, (zixel_water_top - surface) / zixel_tile_scale);
}
