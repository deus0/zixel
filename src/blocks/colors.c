// what each material is in a realm's theme (its harmony, lightness and chroma), by the name a texture's file calls it (res/graphs/textures)
//  - every realm its own hues, soil the base and grass across from it
static void spawn_zixel_color_picks(ecs* world) {
    const struct { const char* name; entity harmony, lightness, chroma; } picks[] = {
        { "soil", zox_id(ColorBase), zox_id(ColorMid), zox_id(ColorMuted) },
        { "grass", zox_id(ColorComplement), zox_id(ColorMid), zox_id(ColorVivid) },
        { "stone", zox_id(ColorNeutral), zox_id(ColorMid), zox_id(ColorMuted) },
        { "sand", zox_id(ColorAnalogous), zox_id(ColorLight), zox_id(ColorMuted) },
        // and the light of the other hues, for what has to be warm whatever the realm (sand.graph)
        { "loam", zox_id(ColorBase), zox_id(ColorLight), zox_id(ColorMuted) },
        { "clay", zox_id(ColorComplement), zox_id(ColorLight), zox_id(ColorMuted) },
        { "ochre", zox_id(ColorTriadic), zox_id(ColorLight), zox_id(ColorMuted) },
        { "chalk", zox_id(ColorSplit), zox_id(ColorLight), zox_id(ColorMuted) },
        { "pebble", zox_id(ColorNeutral), zox_id(ColorLight), zox_id(ColorMuted) },
        { "ore", zox_id(ColorTriadic), zox_id(ColorLight), zox_id(ColorVivid) },
        { "shell", zox_id(ColorNeutral), zox_id(ColorLight), zox_id(ColorVivid) },
        // what's worn, and hair
        { "wood", zox_id(ColorBase), zox_id(ColorMid), zox_id(ColorVivid) },
        { "peat", zox_id(ColorBase), zox_id(ColorDark), zox_id(ColorMuted) },
        { "straw", zox_id(ColorAnalogous), zox_id(ColorLight), zox_id(ColorVivid) },
        { "ash", zox_id(ColorNeutral), zox_id(ColorLight), zox_id(ColorMuted) },
        { "rust", zox_id(ColorAnalogous), zox_id(ColorMid), zox_id(ColorVivid) },
        { "dye", zox_id(ColorSplit), zox_id(ColorMid), zox_id(ColorVivid) },
        { "cloth", zox_id(ColorTriadic), zox_id(ColorMid), zox_id(ColorVivid) },
        { "leaf", zox_id(ColorComplement), zox_id(ColorMid), zox_id(ColorVivid) },
        { "berry", zox_id(ColorAnalogous), zox_id(ColorMid), zox_id(ColorVivid) },
        { "slate", zox_id(ColorNeutral), zox_id(ColorDark), zox_id(ColorVivid) },
        { "hide", zox_id(ColorBase), zox_id(ColorDark), zox_id(ColorVivid) },
        { "moss", zox_id(ColorComplement), zox_id(ColorDark), zox_id(ColorMuted) },
    };
    for (size_t i = 0; i < sizeof(picks) / sizeof(*picks); i++) {
        spawn_color_pick(world, picks[i].name, picks[i].harmony, picks[i].lightness, picks[i].chroma);
    }
}
