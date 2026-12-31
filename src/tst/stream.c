// tst: zixel_stream, a player goes far to the right and the land and its folk come and go with it
//  - it's always over a chunk, there are never more than its reach has, those by the start go, it lands on the ground out there
//  - back at the start the tiles are the same as they were, and who lives there is there again
//  - screenshot (zixel_stream.bmp)
//  - run: bash bsh/tst.sh zixel_stream --game zixel
#define zixel_stream_goes 800           // tiles to the right
#define zixel_stream_step 4             // tiles a frame, many times a run's
#define zixel_stream_columns 9          // most there can be: 3 each way, its own, and those not gone yet
static byte zixel_stream_stage;
static int zixel_stream_x, zixel_stream_over_none, zixel_stream_chunks, zixel_stream_folk;
static byte zixel_stream_tiles[4][chunk2_length * chunk2_length];

static void zixel_stream_put(ecs* world, entity character, lint seed, int x) {
    const float2 to = { (x + 0.5f) * zixel_tile_scale, (zixel_height_at(seed, x) + 4) * zixel_tile_scale };
    zox_setv(character, Position2, to);
    zox_setv(character, LastPosition2, to);
    zox_setv(character, Velocity2D, float2_zero);
}

// the chunks of the start's column, 0 one's missing
static byte zixel_stream_start(ecs* world, entity terrain, byte tiles[4][chunk2_length * chunk2_length]) {
    const int2 rows = zixel_rows;
    for (int i = 0; i < 4; i++) {
        const entity chunk = find_chunk2(world, terrain, (int2) { 0, rows.x + i });
        if (!chunk) {
            return 0;
        }
        to_array_TileNode(zox_get(chunk, TileNode), chunk2_depth, tiles[i]);
    }
    return 1;
}

static entity zixel_stream_met(ecs* world, entity realm, int place) {
    zox_each_child(world, realm, zox_id(Folk), folk) {
        if (zox_getv(folk, FolkPlace) == place) {
            return folk;
        }
    }
    return 0;
}

static byte zixel_stream_ready(ecs* world) {
    const entity character = zox_get_link(world, dbg_player, CharacterLink);
    zox_tst_waiting = "the player to play";
    if (zox_getv(dbg_player, PlayerState) != zox_player_state_playing || !zox_valid(character) || !zox_has(character, LastPosition2)) {
        return 0;
    }
    const entity terrain = zox_get_link(world, character, TerrainLink), realm = zox_get_parent(world, terrain);
    const lint seed = zox_getv(realm, Seed);
    const float2 at = zox_getv(character, Position2);
    entity_array_d* chunks = zox_children_collect(world, terrain, zox_id(Chunk2));
    entity_array_d* folk = zox_children_collect(world, realm, zox_id(Folk));
    const int chunks_count = chunks->size, folk_met = folk->size;
    int meshing = 0;
    for (size_t i = 0; i < chunks->size; i++) {
        const entity mesh = get_chunk2_mesh(world, chunks->data[i], zox_block_material_solid);
        meshing += !mesh || zox_has(mesh, GenerateTileMesh2) || zox_has(mesh, MeshDirty);
    }
    dispose_entity_array_d(chunks);
    dispose_entity_array_d(folk);
    zixel_stream_chunks = int_max(zixel_stream_chunks, chunks_count);
    zixel_stream_folk = int_max(zixel_stream_folk, folk_met);
    switch (zixel_stream_stage) {
        case 0:
            zox_tst_waiting = "who lives by the start";
            if (!zixel_stream_met(world, realm, 0)) {
                return 0;
            }
            zox_tst_check(zixel_stream_start(world, terrain, zixel_stream_tiles), "the start has no land");
            break;
        case 1: {
            zox_tst_waiting = "the way there";
            zixel_stream_x += zixel_stream_step;
            zixel_stream_put(world, character, seed, zixel_stream_x);
            const int2 under = chunk2_world_to_chunk((int2) { zixel_stream_x, zixel_height_at(seed, zixel_stream_x) });
            zixel_stream_over_none += !find_chunk2(world, terrain, under);
            if (zixel_stream_x < zixel_stream_goes) {
                return 0;
            }
            break;
        }
        case 2:
            zox_tst_waiting = "the land out there";
            if (chunks_count < 28 || meshing || !zox_getv(character, Grounded)) {
                return 0;
            }
            zox_tst_check(float_abs(at.x / zixel_tile_scale - zixel_stream_goes) < 2, "it's at [%f], not where it went", at.x);
            zox_tst_check(!find_chunk2(world, terrain, int2_zero), "the land by the start stayed");
            zox_tst_check(!zixel_stream_met(world, realm, 0), "who lives by the start stayed");
            break;
        case 3:
            zox_tst_waiting = "one who lives out there";
            if (!zixel_stream_met(world, realm, zixel_stream_goes / folk_apart) && !zixel_stream_met(world, realm, zixel_stream_goes / folk_apart - 1) &&
                !zixel_stream_met(world, realm, zixel_stream_goes / folk_apart + 1)) {      // a place under water has no one
                return 0;
            }
            snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path("zixel_stream.bmp"));
            break;
        case 4:
            if (zox_screenshot_request[0]) {
                return 0;
            }
            zixel_stream_put(world, character, seed, 0);
            break;
        case 5: {
            zox_tst_waiting = "the start again";
            zixel_stream_put(world, character, seed, 0);        // held up till there's land under it
            byte tiles[4][chunk2_length * chunk2_length];
            if (!zixel_stream_start(world, terrain, tiles) || !zixel_stream_met(world, realm, 0)) {
                return 0;
            }
            zox_tst_check(!memcmp(tiles, zixel_stream_tiles, sizeof(tiles)), "the start came back another");
            break;
        }
        case 6:
            return 1;
    }
    zixel_stream_stage++;
    return 0;
}

static void zixel_stream_check(ecs* world) {
    (void) world;
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
    zox_tst_check(!zixel_stream_over_none, "it was over no land for [%i] frames", zixel_stream_over_none);
    zox_tst_check(zixel_stream_chunks <= zixel_stream_columns * 4, "there were [%i] chunks at once", zixel_stream_chunks);
    zox_tst_check(zixel_stream_folk <= 2 * folk_goes_at / folk_apart + 1, "there were [%i] folk at once", zixel_stream_folk);
    zox_log("[tst] [metric] at most [%i] chunks and [%i] folk", zixel_stream_chunks, zixel_stream_folk);
}
