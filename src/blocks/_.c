enum {
    zixel_grass = 1,
    zixel_dirt,
    zixel_stone,
    zixel_sand,
    zixel_snow,
    zixel_clay,
    zixel_moss,
    zixel_slate,
    zixel_crystal,
    zixel_brick,
    zixel_water,
    zixel_blocks_end
};

#include "colors.c"

// a realm's tiles, each drawn by the graph of its name (res/graphs/textures), odd of a hundred its odd one
static void spawn_zixel_blocks(ecs* world, entity realm, lint seed) {
    const struct { byte index; const char* name; entity kind; byte odd; } blocks[] = {
        { zixel_grass, "grass", zox_id(BlockGrass), 8 }, { zixel_dirt, "dirt", zox_id(BlockSoil), 8 },
        { zixel_stone, "stone", zox_id(BlockStone), 7 }, { zixel_sand, "sand", zox_id(BlockSand), 5 },
        { zixel_snow, "snow", zox_id(BlockSnow), 8 }, { zixel_clay, "clay", zox_id(BlockSoil), 12 },
        { zixel_moss, "moss", zox_id(BlockStone), 10 }, { zixel_slate, "slate", zox_id(BlockStone), 9 },
        { zixel_crystal, "crystal", zox_id(BlockOre), 20 }, { zixel_brick, "brick", zox_id(BlockStone), 14 } };
    for (size_t i = 0; i < sizeof(blocks) / sizeof(*blocks); i++) {
        const char* name = blocks[i].name;
        spawn_block2_graph(world, realm, blocks[i].index, seed_of(seed, name, 0), name, color_white, blocks[i].kind,
            find_texture_graph(world, name), blocks[i].odd, 0);
    }
    spawn_block2_liquid(world, realm, zixel_water, seed_of(seed, "water", 0), "water", 0);
}

// what stands behind the ground: its graph by its name, the block it's on, its chance of a hundred spots, how many looks it has
static void spawn_zixel_scenery(ecs* world, entity realm) {
    const struct { const char* name; byte block, chance, looks; } kinds[] = {
        { "tree", zixel_grass, 38, 4 }, { "pine", zixel_grass, 22, 3 }, { "bush", zixel_grass, 26, 3 }, { "snag", zixel_grass, 6, 2 },
        { "snag", zixel_sand, 25, 2 }, { "pine", zixel_snow, 45, 3 }, { "snag", zixel_snow, 12, 2 } };
    for (size_t i = 0; i < sizeof(kinds) / sizeof(*kinds); i++) {
        spawn_scenery2_kind(world, realm, kinds[i].name, kinds[i].block, kinds[i].chance, find_texture_graph(world, kinds[i].name), kinds[i].looks);
    }
}
