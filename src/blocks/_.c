enum {
    zixel_grass = 1,
    zixel_dirt,
    zixel_stone,
    zixel_sand
};

#define zixel_soil_color (color) { 122, 82, 54, 255 }
// how many in a hundred are their odd ones
#define zixel_odd_soil 8
#define zixel_odd_stone 7
#define zixel_odd_sand 5

#include "graphs.c"

static void spawn_zixel_blocks(ecs* world, entity realm, lint seed) {
    spawn_block2_graph(world, realm, zixel_grass, seed_of(seed, "grass", 0), "grass",
        (color) { 92, 158, 62, 255 }, zox_id(BlockGrass), zixel_graph_grass, zixel_odd_soil, 0);
    spawn_block2_graph(world, realm, zixel_dirt, seed_of(seed, "dirt", 0), "dirt",
        zixel_soil_color, zox_id(BlockSoil), zixel_graph_dirt, zixel_odd_soil, 0);
    spawn_block2_graph(world, realm, zixel_stone, seed_of(seed, "stone", 0), "stone",
        (color) { 120, 122, 132, 255 }, zox_id(BlockStone), zixel_graph_stone, zixel_odd_stone, 0);
    spawn_block2_graph(world, realm, zixel_sand, seed_of(seed, "sand", 0), "sand",
        (color) { 220, 194, 122, 255 }, zox_id(BlockSand), zixel_graph_sand, zixel_odd_sand, 0);
}
