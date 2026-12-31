// a realm's tile blocks
void zixel_blocks_spawn_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_out(GenerateCounter);
    zox_sys_in(Seed);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_o(GenerateCounter, counter);
        zox_sys_i(Seed, seed);
        generate_step_end(world, e, zox_id(GenerateBlocks), counter);
        spawn_color_theme(world, e, seed_of(seed->value, "colors", 0));
        spawn_zixel_blocks(world, e, seed->value);
        spawn_zixel_scenery(world, e);
    }
    zox_sys_on_end();
} zoxd_system(zixel_blocks_spawn_system);

// a realm starts generating (core Generating): its blocks are work to do
static void zixel_blocks_generate_event(iter* it) {
    generate_steps_begin(it, zox_id(GenerateBlocks));
}

#define zixel_tile_scale 0.5f
#define zixel_gravity 30.0f
#define zixel_reach 3                   // columns of chunks made each way round a player
#define zixel_rows (int2) { -2, 1 }     // of chunks, the land's from its deep to its sky
#define zixel_most 100000               // tiles one can go each way, a place is less and less exact further out
#define zixel_noise_from 1048576.0      // the noise's own middle: at its 0 it's a mirror, this far no one comes to it
#define zixel_hill_frequency 0.03
#define zixel_hill_height 36            // from the lowest valley to the highest hill, tiles
#define zixel_sand_height -4            // ground this low is sand
#define zixel_snow_height 3             // and this high has snow on it
#define zixel_soil_depth 3
#define zixel_slate_depth 5             // where the deep's rock starts, up to zixel_slate_rolls lower
#define zixel_slate_rolls 3
#define zixel_ruin_length 32            // columns, a wall's buried somewhere in each or none is

// a side view: the ground's top tile in a column, hills rolling
static int zixel_height_at(lint seed, int x) {
    const double height = perlin_octaves(zixel_noise_from + x, zixel_noise_from, zixel_hill_frequency, (uint) seed_of(seed, "hills", 0), 3);
    return (int) floor((height - 0.45) * zixel_hill_height);
}

// 0 to 1, each use of it its own by its name
static double zixel_noise(lint seed, const char* name, int x, int y, double frequency) {
    return perlin_octaves(zixel_noise_from + x, zixel_noise_from + y, frequency, (uint) seed_of(seed, name, 0), 2) / 0.75;     // what two octaves add up to
}

// a pocket of something in what's round it: where its noise is over a least
static byte zixel_vein(lint seed, const char* name, int2 tile, double frequency, double least) {
    return zixel_noise(seed, name, tile.x, tile.y, frequency) > least;
}

// a buried wall: a few tiles long, its top a tile or two under the ground and broken, one in two lengths of the land
static byte zixel_ruin_at(lint seed, int2 tile, int depth) {
    const int part = (int) floorf(tile.x / (float) zixel_ruin_length);
    const uint roll = (uint) seed_of(seed, "ruin", (uint) part);
    const int wide = 5 + (roll >> 1) % 5, from = part * zixel_ruin_length + (roll >> 5) % (zixel_ruin_length - wide);
    if (roll & 1 || tile.x < from || tile.x >= from + wide) {
        return 0;
    }
    const uint broken = (uint) seed_of(seed, "ruin top", (uint) tile.x);
    return depth >= 1 + (int) (broken % 3) && depth <= 5 + (int) (broken / 3 % 2);
}

static byte zixel_tile_at(lint seed, int2 tile) {
    const int height = zixel_height_at(seed, tile.x);
    const int depth = height - tile.y;
    if (depth < 0) {
        return 0;
    }
    const byte sandy = height <= zixel_sand_height;
    if (zixel_ruin_at(seed, tile, depth)) {
        return zixel_brick;
    }
    if (depth <= zixel_soil_depth) {
        return sandy ? zixel_sand : height >= zixel_snow_height && depth <= 1 ? zixel_snow : depth == 0 ? zixel_grass :
            zixel_vein(seed, "clay", tile, 0.13, 0.62) ? zixel_clay : zixel_dirt;
    }
    const int slate = zixel_slate_depth + (int) (zixel_noise(seed, "slate", tile.x, 0, 0.09) * zixel_slate_rolls);
    if (depth >= slate) {
        return zixel_vein(seed, "crystal", tile, 0.17, 0.58) ? zixel_crystal : zixel_slate;
    }
    return depth <= zixel_soil_depth + 2 && !sandy && zixel_vein(seed, "moss", tile, 0.1, 0.5) ? zixel_moss : zixel_stone;
}

// how far a body of a size can go from the middle
static float2 zixel_edge(float2 size) {
    return (float2) { zixel_most * zixel_tile_scale - size.x, -zixel_rows.x * chunk2_length * zixel_tile_scale };
}

static void spawn_zixel_terrain(ecs* world, entity realm) {
    const entity parent = spawn_chunk2_parent(world, realm);
    const int2 rows = zixel_rows;
    // round where a player starts, the rest as it's come to
    spawn_chunks2(world, parent, (int2) { -zixel_reach, rows.x }, (int2) { zixel_reach, rows.y }, zox_getv(realm, Seed), zixel_tile_at);
    set_terrain2_streamed(world, parent, rows, zixel_tile_at);
    mesh_chunk2_parent(world, parent, spawn_tilemap2(world, realm), zixel_tile_scale);
}
