#define folk_listens 2.5        // seconds after a line, one still there hears the next

// who a character is by: who it's talked with till it leaves, else the nearest near enough
static entity folk_beside(ecs* world, entity realm, float2 at, entity talks) {
    if (zox_valid(talks) && float2_distance(at, zox_getv(talks, Position2)) < folk_leaves * zixel_tile_scale) {
        return talks;
    }
    entity nearest = 0;
    float closest = folk_near * zixel_tile_scale;
    zox_each_child(world, realm, zox_id(Folk), folk) {
        const float distance = float2_distance(at, zox_getv(folk, Position2));
        if (distance < closest) {
            closest = distance;
            nearest = folk;
        }
    }
    return nearest;
}

// each player's bubble: who it's by says a line, the next as one stays, till all are said. Left, it's gone
void folk_talk_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(PlayerState);
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_sys_i(PlayerState, state);
        const entity canvas = player_own_canvas(world, e), camera = zox_get_link(world, e, CameraLink);
        if (!zox_valid(canvas) || !zox_valid(camera)) {
            continue;
        }
        entity bubble = 0;
        zox_each_child(world, canvas, zox_id(FolkBubble), shown) {
            bubble = zox_has(shown, UIClosing) ? bubble : shown;
        }
        const entity talks = bubble ? zox_get_link(world, bubble, FolkBubbleLink) : 0;
        const entity character = zox_get_link(world, e, CharacterLink), realm = zox_get_link(world, zox_get_parent(world, e), RealmLink);
        const entity folk = state->value == zox_player_state_playing && is_npc2_prey(world, character) && zox_valid(realm) ?
            folk_beside(world, realm, zox_getv(character, Position2), talks) : 0;
        if (bubble && (folk != talks || !folk)) {
            ui_pop_out(world, bubble);
            continue;       // the next one's once this one's closing
        }
        if (!folk) {
            continue;
        }
        if (!bubble) {
            spawn_folk_bubble(world, canvas, camera, folk);
            continue;
        }
        int to;
        zox_setv(bubble, LayoutPosition, folk_bubble_place(world, canvas, camera, folk, zox_getv(bubble, LayoutSize), &to));
        const entity tail = zox_get_child_by_id(world, bubble, zox_id(FolkTail));
        if (zox_valid(tail)) {
            zox_setv(tail, LayoutPosition, folk_tail_place(to));
        }
        const double said = zox_getv(bubble, FolkSaid);
        const byte count = zox_getv(folk, Count);
        if (said && count % folk_lines && zox_current_time - said > folk_listens) {
            ui_pop_out(world, bubble);
        }
    }
    zox_sys_on_end();
} zoxd_system(folk_talk_system);
