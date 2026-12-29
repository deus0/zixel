enum {
    zixel_grass = 1,
    zixel_dirt,
    zixel_stone,
    zixel_sand
};

#include "colors.c"

// a realm's tiles, each drawn by the graph of its name (res/graphs/textures), odd of a hundred its odd one
static void spawn_zixel_blocks(ecs* world, entity realm, lint seed) {
    const struct { byte index; const char* name; entity kind; byte odd; } blocks[] = {
        { zixel_grass, "grass", zox_id(BlockGrass), 8 }, { zixel_dirt, "dirt", zox_id(BlockSoil), 8 },
        { zixel_stone, "stone", zox_id(BlockStone), 7 }, { zixel_sand, "sand", zox_id(BlockSand), 5 } };
    for (size_t i = 0; i < sizeof(blocks) / sizeof(*blocks); i++) {
        const char* name = blocks[i].name;
        spawn_block2_graph(world, realm, blocks[i].index, seed_of(seed, name, 0), name, color_white, blocks[i].kind,
            find_texture_graph(world, name), blocks[i].odd, 0);
    }
}
