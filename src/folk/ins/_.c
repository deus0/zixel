// one of the people at its home, stood on the ground
static entity spawn_folk(ecs* world, entity realm, entity terrain, int place) {
    const lint seed = zox_getv(realm, Seed);
    const byte who = folk_person_at(seed, place);
    const folk_person* person = &folk_people[who];
    const entity graph = find_texture_graph(world, "character2");
    if (!graph) {
        zox_loge("the folk have no picture");
        return 0;
    }
    const int x = folk_home(seed, place);
    const float2 size = { 0.5f * person->size, 0.95f * person->size };
    const float ground = (zixel_height_at(seed, x) + 1) * zixel_tile_scale;
    const lint own = seed_of(seed, person->name, 0);
    zox_instance(prefab_character2);
    zox_add(e, Folk);
    set_ZoxName(world, e, person->name);
    zox_setv(e, Seed, own);         // its voice too
    zox_setv(e, ByteValue, who);
    zox_setv(e, FolkPlace, place);
    zox_setv(e, Count, 0);
    zox_setv(e, Scale1, person->size);
    zox_setv(e, FolkGround, ((float2) { (x - folk_flat(seed, x, -1) + 0.5f) * zixel_tile_scale, (x + folk_flat(seed, x, 1) + 0.5f) * zixel_tile_scale }));
    set_tile_body(world, e, terrain, (float2) { (x + 0.5f) * zixel_tile_scale, ground + size.y / 2 }, size);
    set_character2_jumper(world, e, zixel_gravity);
    zox_setv(e, Bounds2D, zixel_edge(size));
    zox_setv(e, FlipX, own & 1);
    // its picture, as character2_picture's but by its own seed
    zox_remove(e, TextureGPULink);
    zox_setv(e, PictureScale, (float) zox_getv(graph, TextureSize).x / character2_pixels);
    zox_setv(e, PictureFlip, own & 1);
    zox_setv(e, Character2Doing, 255);
    add_flow_player(world, e, spawn_texture_group(world, realm, graph, own));
    if (zox_valid(shader_textured2D)) {
        link_gpu_material(world, e, shader_textured2D);
    }
    zox_set_parent(world, e, realm);
    return e;
}
