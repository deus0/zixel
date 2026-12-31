#define folk_comes 64           // tiles from a player to a home whose one is there, less than the land round them (zixel_reach)
#define folk_goes_at 96         // and from where it's gone

// tiles from a place to the nearest of the players
static float folk_away(ecs* world, const entity* players, int count, int place) {
    float nearest = FLT_MAX;
    for (int i = 0; i < count; i++) {
        nearest = float_min(nearest, float_abs(zox_getv(players[i], Position2).x / zixel_tile_scale - place * folk_apart));
    }
    return nearest;
}

// the land one strolls on is made
static byte folk_has_ground(ecs* world, entity terrain, lint seed, int place) {
    const int x = folk_home(seed, place), y = zixel_height_at(seed, x);
    return find_chunk2(world, terrain, chunk2_world_to_chunk((int2) { x - folk_strolls, y })) &&
        find_chunk2(world, terrain, chunk2_world_to_chunk((int2) { x + folk_strolls, y }));
}

// the place nearest to a player that no one's at yet, on dry land, 0 there's none
static byte folk_place_empty(ecs* world, const entity* players, int count, const entity_array_d* folk, lint seed, int* empty) {
    float nearest = folk_comes + 0.5f;
    byte found = 0;
    for (int i = 0; i < count; i++) {
        const int by = (int) roundf(zox_getv(players[i], Position2).x / zixel_tile_scale / folk_apart);
        for (int place = by - folk_comes / folk_apart; place <= by + folk_comes / folk_apart; place++) {
            const float away = folk_away(world, players, count, place);
            byte taken = away >= nearest || zixel_is_wet(seed, folk_home(seed, place));      // no one lives under water
            for (size_t j = 0; j < folk->size && !taken; j++) {
                taken = zox_getv(folk->data[j], FolkPlace) == place;
            }
            if (!taken) {
                nearest = away;
                *empty = place;
                found = 1;
            }
        }
    }
    return found;
}

// the folk of the land round the players: they come one by one, the nearest first, and go as they're left far behind
//  - one comes once no picture waits to be drawn: a frame draws only so many (textures' budget), so the ground and what
//    stands on it are drawn before them
void folk_arrive_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_query();
    int waiting = 0;
    zox_sys_query_begin();
    while (zox_sys_query_loop()) {
        waiting += it2.count;
    }
    zox_sys_query_end();
    entity players[max_players];
    const int count = get_npc2_prey(world, players);
    zox_sys_begin();
    zox_sys_in(Seed);
    for (int i = 0; count && i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(Seed, seed);
        const entity terrain = zox_get_child_by_id(world, e, zox_id(Chunk2Parent));
        if (!zox_valid(terrain)) {
            continue;
        }
        entity_array_d* folk = zox_children_collect(world, e, zox_id(Folk));
        for (size_t j = 0; j < folk->size; j++) {
            if (folk_away(world, players, count, zox_getv(folk->data[j], FolkPlace)) > folk_goes_at) {
                zox_delete(folk->data[j]);
            }
        }
        int place;
        if (!waiting && folk_place_empty(world, players, count, folk, seed->value, &place) && folk_has_ground(world, terrain, seed->value, place)) {
            spawn_folk(world, e, terrain, place);
        }
        dispose_entity_array_d(folk);
    }
    zox_sys_on_end();
} zoxd_system(folk_arrive_system);
