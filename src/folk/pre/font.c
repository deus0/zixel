// the engine's font has no ' nor ", they're drawn as a ?: their shapes, pairs of points round each on its grid
static const byte2 folk_apostrophe[] = {
    { 152, 189 }, { 152, 252 }, { 152, 252 }, { 102, 252 }, { 102, 252 }, { 102, 189 }, { 102, 189 }, { 152, 189 } };
static const byte2 folk_quote[] = {
    { 102, 189 }, { 102, 252 }, { 102, 252 }, { 52, 252 }, { 52, 252 }, { 52, 189 }, { 52, 189 }, { 102, 189 },
    { 202, 189 }, { 202, 252 }, { 202, 252 }, { 152, 252 }, { 152, 252 }, { 152, 189 }, { 152, 189 }, { 202, 189 } };

static void spawn_folk_letters(ecs* world) {
    entity fonts[256];
    const int count = zox_get_children(world, get_font_style_using(), fonts, 256);
    const byte apostrophe = convert_ascii('\''), quote = convert_ascii('"');
    if (count > int_max(apostrophe, quote)) {
        set_font(world, fonts[apostrophe], folk_apostrophe, sizeof(folk_apostrophe) / sizeof(byte2));
        set_font(world, fonts[quote], folk_quote, sizeof(folk_quote) / sizeof(byte2));
    }
}
