// the tiles' graphs: each draws all of its tile's looks, told its open sides ("open") and if it's an odd one ("odd")
//  - lengths are in 32nds of a tile
typedef struct {
    entity graph, last;
} ZixelGraph;

static ZixelGraph zixel_graph(ecs* world, const char* name) {
    ZixelGraph at = { texture_graph(world, name) };
    texture_graph_color(world, at.graph, "fill", color_white);
    texture_graph_int(world, at.graph, "seed", 0);
    texture_graph_byte(world, at.graph, "open", 0);
    texture_graph_byte(world, at.graph, "odd", 0);
    return at;
}

// a node in the graph's colour named, lightened by light
static entity zixel_node(ecs* world, ZixelGraph* at, entity tag, const char* color_name, float light) {
    const entity node = texture_graph_node(world, at->graph, &at->last, tag);
    texture_node_wire(world, at->graph, node, zox_id(PinColor), color_name);
    texture_node_wire(world, at->graph, node, zox_id(PinSeed), "seed");
    texture_node_float(world, node, zox_id(PinLight), light);
    return node;
}

static void zixel_node_byte(ecs* world, entity node, entity role, byte value) {
    const entity e = spawn_node_input(world, node, role, 0, 0);
    zox_setv(e, ByteValue, value);
}

static entity zixel_specks(ecs* world, ZixelGraph* at, const char* color_name, float light, byte count, float width) {
    const entity node = zixel_node(world, at, zox_id(SpecksNode), color_name, light);
    zixel_node_byte(world, node, zox_id(PinCount), count);
    texture_node_float(world, node, zox_id(PinWidth), width);
    return node;
}

// a band along the open ones of sides
static void zixel_edge(ecs* world, ZixelGraph* at, const char* color_name, float light, byte sides, float width, float ragged, float amount) {
    const entity node = zixel_node(world, at, zox_id(EdgeNode), color_name, light);
    texture_node_wire(world, at->graph, node, zox_id(PinOpen), "open");
    zixel_node_byte(world, node, zox_id(PinSides), sides);
    texture_node_float(world, node, zox_id(PinWidth), width);
    texture_node_float(world, node, zox_id(PinRagged), ragged);
    texture_node_float(world, node, zox_id(PinAmount), amount);
}

static entity zixel_graph_end(ecs* world, ZixelGraph* at) {
    const entity corners = texture_graph_node(world, at->graph, &at->last, zox_id(CornersNode));
    texture_node_wire(world, at->graph, corners, zox_id(PinOpen), "open");
    texture_node_float(world, corners, zox_id(PinRound), 7);
    texture_graph_node(world, at->graph, &at->last, zox_id(TextureOutputNode));
    return at->graph;
}

#define zixel_walls (texture_open_left | texture_open_right | texture_open_bottom)

static void zixel_soil(ecs* world, ZixelGraph* at, const char* soil) {
    zixel_node(world, at, zox_id(FillNode), soil, 0);
    zixel_specks(world, at, soil, -0.16f, 3, 6);
    zixel_specks(world, at, soil, 0.16f, 3, 4);
    texture_node_wire(world, at->graph, zixel_specks(world, at, "pebble", 0, 2, 8), zox_id(PinShown), "odd");
}

static entity spawn_zixel_graph_dirt(ecs* world, color pebble) {
    ZixelGraph at = zixel_graph(world, "tile_dirt");
    texture_graph_color(world, at.graph, "pebble", pebble);
    zixel_soil(world, &at, "fill");
    zixel_edge(world, &at, "fill", -0.32f, zixel_walls | texture_open_top, 2, 1.5f, 0.1f);
    return zixel_graph_end(world, &at);
}

// blades hanging over its soil
static entity spawn_zixel_graph_grass(ecs* world, color soil, color pebble) {
    ZixelGraph at = zixel_graph(world, "tile_grass");
    texture_graph_color(world, at.graph, "soil", soil);
    texture_graph_color(world, at.graph, "pebble", pebble);
    zixel_soil(world, &at, "soil");
    zixel_edge(world, &at, "soil", -0.32f, zixel_walls, 2, 1.5f, 0.1f);
    zixel_edge(world, &at, "fill", 0, texture_open_top, 8, 6, 0.3f);
    return zixel_graph_end(world, &at);
}

static entity spawn_zixel_graph_stone(ecs* world, color ore) {
    ZixelGraph at = zixel_graph(world, "tile_stone");
    texture_graph_color(world, at.graph, "ore", ore);
    zixel_node(world, &at, zox_id(FillNode), "fill", 0);
    const entity cells = zixel_node(world, &at, zox_id(CellsNode), "fill", -0.38f);
    zixel_node_byte(world, cells, zox_id(PinCount), 2);
    texture_node_float(world, cells, zox_id(PinWidth), 2.4f);
    texture_node_float(world, cells, zox_id(PinAmount), 0.1f);
    texture_node_wire(world, at.graph, zixel_specks(world, &at, "ore", 0, 3, 6), zox_id(PinShown), "odd");
    zixel_edge(world, &at, "fill", -0.4f, zixel_walls | texture_open_top, 2, 1.5f, 0.1f);
    return zixel_graph_end(world, &at);
}

static entity spawn_zixel_graph_sand(ecs* world, color shell) {
    ZixelGraph at = zixel_graph(world, "tile_sand");
    texture_graph_color(world, at.graph, "shell", shell);
    zixel_node(world, &at, zox_id(FillNode), "fill", 0);
    const entity ripples = zixel_node(world, &at, zox_id(RipplesNode), "fill", 0);
    zixel_node_byte(world, ripples, zox_id(PinCount), 2);
    texture_node_float(world, ripples, zox_id(PinAmount), 0.07f);
    zixel_specks(world, &at, "fill", -0.14f, 3, 2);
    texture_node_wire(world, at.graph, zixel_specks(world, &at, "shell", 0, 1, 7), zox_id(PinShown), "odd");
    zixel_edge(world, &at, "fill", -0.2f, zixel_walls, 1.8f, 1.2f, 0.05f);
    zixel_edge(world, &at, "fill", 0.13f, texture_open_top, 2, 2, 0.05f);
    return zixel_graph_end(world, &at);
}

entity zixel_graph_dirt, zixel_graph_grass, zixel_graph_stone, zixel_graph_sand;

static void spawn_zixel_graphs(ecs* world) {
    const color pebble = { 150, 140, 130, 255 };
    zixel_graph_dirt = spawn_zixel_graph_dirt(world, pebble);
    zixel_graph_grass = spawn_zixel_graph_grass(world, zixel_soil_color, pebble);
    zixel_graph_stone = spawn_zixel_graph_stone(world, (color) { 190, 150, 90, 255 });
    zixel_graph_sand = spawn_zixel_graph_sand(world, (color) { 245, 236, 214, 255 });
}
