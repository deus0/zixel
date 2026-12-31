#define folk_ink ((color) { 28, 24, 46, 255 })      // as the characters' outlines
#define folk_paper ((color) { 250, 246, 234, 255 })
#define folk_columns 24         // letters a line
#define folk_font 7             // all in pixels before ui_scale
#define folk_margin 7
#define folk_edge 2             // the ink round it
#define folk_tail 16            // its picture's size (res/graphs/textures/tail.graph)
#define folk_tail_tall 11       // of it, what hangs under the bubble

// a person's own colour in its realm, its name's
static color folk_color(ecs* world, entity realm, byte who) {
    const entity harmonies[] = { zox_id(ColorComplement), zox_id(ColorTriadic), zox_id(ColorSplit), zox_id(ColorAnalogous) };
    return find_color(world, realm, harmonies[who % 4], zox_id(ColorMid), zox_id(ColorVivid), (color) { 92, 84, 160, 255 });
}

static entity spawn_folk_panel(ecs* world, entity parent, float2 anchor, int2 position, int2 size, color fill, byte layer) {
    const entity e = spawn_uic(world, prefab_element_frame, parent, anchor, position, size, size, fill, folk_ink);
    zox_setv(e, Layer, layer);
    zox_setv(e, OutlineThickness, folk_edge * ui_scale);
    zox_setv(e, FrameCorner, 3 * ui_scale);
    return e;
}

static int2 folk_tail_place(int to) {
    return (int2) { to, (folk_tail / 2 - folk_tail_tall) * ui_scale };
}

// a bubble over a head in the world, wholly on the screen: its middle, and how far from that its tail is (to)
static int2 folk_bubble_place(ecs* world, entity canvas, entity camera, entity folk, int2 size, int* to) {
    const int2 screen = zox_getv(canvas, LayoutSize);
    const float2 at = zox_getv(folk, Position2);
    const float head = at.y + 0.72f * zox_getv(folk, Scale1);
    const float4 seen = camera_project_point(zox_getv(camera, ViewProjectionMatrix), (float3) { at.x, head, 0 });
    const int edge = 4 * ui_scale, x = (int) ((seen.x + 1) / 2 * screen.x);
    const int middle = int_clamp(x, size.x / 2 + edge, screen.x - size.x / 2 - edge), reach = size.x / 2 - folk_tail * ui_scale;
    *to = int_clamp(x - middle, -reach, reach);
    return (int2) { middle,
        int_clamp((int) ((seen.y + 1) / 2 * screen.y) + folk_tail_tall * ui_scale + size.y / 2, size.y / 2 + edge, screen.y - size.y / 2 - edge - folk_font * ui_scale * 2) };
}

// the line one says next, in a bubble as large as all of it: a tab with its name, its words typed out, a tail to its head
static entity spawn_folk_bubble(ecs* world, entity canvas, entity camera, entity folk) {
    const byte who = zox_getv(folk, ByteValue), said = zox_getv(folk, Count);
    const folk_person* person = &folk_people[who];
    char text[256];
    snprintf(text, sizeof(text), "%s", person->lines[said % folk_lines]);
    text_wrap(text, folk_columns);
    int columns = 0, rows = 1;
    for (int i = 0, column = 0; text[i]; i++) {
        column = text[i] == '\n' ? 0 : column + 1;
        rows += text[i] == '\n';
        columns = int_max(columns, column);
    }
    const int font = folk_font * ui_scale, margin = folk_margin * ui_scale;
    const int2 words = { columns * font, rows * font + (rows - 1) * default_line_padding };
    const int2 name = { (int) strlen(person->name) * font + 8 * ui_scale, font + 6 * ui_scale };
    const int2 size = { int_max(words.x, name.x + 4 * ui_scale) + margin * 2, words.y + margin * 2 };
    int to;
    const int2 position = folk_bubble_place(world, canvas, camera, folk, size, &to);
    const entity e = spawn_folk_panel(world, canvas, float2_zero, position, size, folk_paper, 1);
    zox_set_unique_name(e, "folk_bubble");
    zox_add(e, FolkBubble);
    zox_setv(e, FolkSaid, 0);
    zox_link(world, e, FolkBubbleLink, folk);
    const entity tail = find_texture_graph(world, "tail");
    if (tail) {
        const int2 tail_size = int2_single(folk_tail * ui_scale);
        const entity picture = spawn_ui(world, prefab_element, e, (float2) { 0.5f, 0 },
            folk_tail_place(to), tail_size, tail_size);
        zox_add(picture, FolkTail);
        zox_setv(picture, Layer, 2);        // over its edge
        zox_link(world, picture, MeshTextureLink, spawn_texture_frame(world, picture, tail, 0, 0, 0));
    }
    const entity tab = spawn_folk_panel(world, e, (float2) { 0, 1 }, (int2) { margin + name.x / 2, name.y / 2 - folk_edge * ui_scale }, name,
        folk_color(world, zox_get_parent(world, folk), who), 2);
    const entity title = spawn_text(world, prefab_text, tab, int2_zero, float2_half, font, zox_alignment_centre, byte2_single(0), person->name, folk_paper, folk_ink);
    zox_setv(title, Layer, 3);
    const entity label = spawn_text(world, prefab_folk_words, e, (int2) { margin, -margin }, (float2) { 0, 1 }, font,
        zox_alignment_top_left, byte2_single(0), "", folk_ink, folk_ink);
    zox_setv(label, Layer, 2);
    zox_setv(label, LayoutSize, words);
    TargetText target = { 0 };
    snprintf(target.value, sizeof(target.value), "%s", text);
    zox_set_ptr(label, TargetText, target);
    zox_setv(label, AnimateTextBegin, zox_current_time);
    zox_link(world, label, SpeakerLink, folk);
    ui_pop_in(world, e);
    return e;
}
