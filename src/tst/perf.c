// tst: perf_zixel_pictures, a frame of the world with its scenery, without it, then with 200 characters in view, all in one run
//  - run: bash bsh/tst.sh perf_zixel_pictures --game zixel --fresh --gpu
#define zixel_perf_frames 240
#define zixel_perf_characters 200
static int zixel_perf_stage, zixel_perf_frame;
static double zixel_perf_from;

// scenery the view holds some of, a tree's half past its sides
static int zixel_perf_seen(ecs* world, float2 middle) {
    entity_array_d* all = zox_each_collect(world, zox_id(Scenery2));
    int seen = 0;
    for (size_t i = 0; i < all->size; i++) {
        const float2 at = zox_getv(all->data[i], Position2);
        seen += float_abs(at.x - middle.x) < (zixel_view * 16.0f / 9 + 7) / 2 * zixel_tile_scale && float_abs(at.y - middle.y) < zixel_view * zixel_tile_scale;
    }
    zox_log("[tst] [metric] [%i] of [%i] trees and bushes are in view", seen, (int) all->size);
    dispose_entity_array_d(all);
    return seen;
}

static byte zixel_perf_ready(ecs* world) {
    const entity character = zox_get_link(world, dbg_player, CharacterLink);
    zox_tst_waiting = "the player to stand";
    if (zox_getv(dbg_player, PlayerState) != zox_player_state_playing || !zox_valid(character) || !zox_has(character, Grounded) || !zox_getv(character, Grounded)) {
        return 0;
    }
    zox_tst_waiting = "the frames to be timed";
    zox_tst_progress(zixel_perf_stage * 1000 + zixel_perf_frame);
    if (++zixel_perf_frame == zixel_perf_frames / 2) {      // the first half settles
        zixel_perf_from = get_time_ms();
    }
    if (zixel_perf_frame < zixel_perf_frames * 3 / 2) {
        return 0;
    }
    const char* const whats[] = { "with_scenery", "without", "with_200_characters" };
    zox_tst_perf(whats[zixel_perf_stage], (get_time_ms() - zixel_perf_from) / zixel_perf_frames, "ms");
    zixel_perf_frame = 0;
    const float2 at = zox_getv(character, Position2);
    if (zixel_perf_stage == 0) {
        zox_tst_check(zixel_perf_seen(world, at), "no scenery is in view");
        entity_array_d* all = zox_each_collect(world, zox_id(Scenery2));
        for (size_t i = 0; i < all->size; i++) {
            zox_delete(all->data[i]);
        }
        dispose_entity_array_d(all);
    } else if (zixel_perf_stage == 1) {
        const entity realm = zox_get_link(world, local_game, RealmLink);
        for (int i = 0; i < zixel_perf_characters; i++) {
            spawn_character2(world, prefab_character2, realm, (float2) { at.x - 5 + 0.5f * (i % 20), at.y - 2 + 0.5f * (i / 20) });
        }
    }
    return ++zixel_perf_stage == 3;
}
