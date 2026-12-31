// a realm's folk come one by one, who lives by its start first, each once no picture waits to be drawn
//  - a frame draws only so many (textures' budget), so the ground and what stands on it are drawn before them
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
    zox_sys_begin();
    zox_sys_out(FolkArrived);
    for (int i = 0; !waiting && i < it->count; i++) {
        zox_sys_e();
        zox_sys_o(FolkArrived, arrived);
        const entity terrain = zox_get_child_by_id(world, e, zox_id(Chunk2Parent));
        if (arrived->value < folk_count && zox_valid(terrain)) {
            const int away = (arrived->value + 1) / 2;
            spawn_folk(world, e, terrain, folk_count / 2 + (arrived->value & 1 ? away : -away));
            arrived->value++;
        }
    }
    zox_sys_on_end();
} zoxd_system(folk_arrive_system);
