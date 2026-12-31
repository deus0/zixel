// tst: zixel_folk, those by the start live in a new realm, on the ground, and one talks to a player that comes by
//  - its bubble has its name's line typed out and it faces the player, the next line comes as one stays, and it's gone as one leaves
//  - screenshot (zixel_folk.bmp)
//  - run: bash bsh/tst.sh zixel_folk --game zixel
static byte zixel_folk_stage;
static entity zixel_folk_met;

static entity zixel_folk_bubble(ecs* world) {
    const entity canvas = player_own_canvas(world, dbg_player);
    const entity bubble = zox_valid(canvas) ? zox_get_child_by_id(world, canvas, zox_id(FolkBubble)) : 0;
    return zox_valid(bubble) ? bubble : 0;
}

static void zixel_folk_go(ecs* world, entity character, float off) {
    const float2 at = zox_getv(zixel_folk_met, Position2);
    const float2 to = { at.x + off * zixel_tile_scale, at.y + (off > folk_leaves ? 6 : 0.2f) };
    zox_setv(character, Position2, to);
    zox_setv(character, LastPosition2, to);
    zox_setv(character, Velocity2D, float2_zero);
}

static byte zixel_folk_ready(ecs* world) {
    const entity character = zox_get_link(world, dbg_player, CharacterLink);
    zox_tst_waiting = "the player to play";
    if (zox_getv(dbg_player, PlayerState) != zox_player_state_playing || !zox_valid(character) || !zox_has(character, LastPosition2)) {
        return 0;
    }
    const entity bubble = zixel_folk_bubble(world);
    switch (zixel_folk_stage) {
        case 0: {
            zox_tst_waiting = "the folk to stand on the ground";
            const entity realm = zox_get_link(world, local_game, RealmLink);
            int count = 0, homes = 0, stood = 0;
            zixel_folk_met = 0;     // the leftmost: who lives by the start has been talking already
            byte met[folk_count] = { 0 };
            zox_each_child(world, realm, zox_id(Folk), folk) {
                count++;
                met[zox_getv(folk, ByteValue)]++;
                homes += abs(zox_getv(folk, FolkPlace)) <= 3;
                stood += zox_getv(folk, Grounded) != 0;
                if (!zixel_folk_met || zox_getv(folk, Position2).x < zox_getv(zixel_folk_met, Position2).x) {
                    zixel_folk_met = folk;
                }
            }
            if (homes < 7 || stood < count) {
                return 0;
            }
            for (int i = 0; i < folk_count; i++) {
                zox_tst_check(met[i] <= 1, "[%s] lives here [%i] times", folk_people[i].name, met[i]);
            }
            const entity terrain = zox_get_child_by_id(world, realm, zox_id(Chunk2Parent));
            zox_each_child(world, realm, zox_id(Folk), one) {
                const float2 at = zox_getv(one, Position2);
                const int2 tile = { (int) floorf(at.x / zixel_tile_scale), (int) floorf(at.y / zixel_tile_scale) };
                zox_tst_check(!chunk2_read_world_tile(world, terrain, tile), "[%s] is inside the ground", zox_getv(one, ZoxName));
            }
            zixel_folk_go(world, character, 2);
            break;
        }
        case 1:
            zox_tst_waiting = "its first line";
            if (!bubble || zox_get_link(world, bubble, FolkBubbleLink) != zixel_folk_met || !zox_getv(bubble, FolkSaid)) {
                return 0;       // else the last one's, on its way out
            }
            zox_tst_check(!zox_getv(zixel_folk_met, FlipX), "it doesn't face who it talks to");
            zox_tst_check(zox_getv(zixel_folk_met, Count) == 1, "it said [%i] lines, not one", zox_getv(zixel_folk_met, Count));
            snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path("zixel_folk.bmp"));
            break;
        case 2:
            zox_tst_waiting = "its next line";
            if (zox_getv(zixel_folk_met, Count) != 2) {
                return 0;
            }
            zixel_folk_go(world, character, folk_leaves + 3);
            break;
        case 3:
            zox_tst_waiting = "its bubble to go";
            return !bubble || zox_get_link(world, bubble, FolkBubbleLink) != zixel_folk_met;
    }
    zixel_folk_stage++;
    return 0;
}

static void zixel_folk_check(ecs* world) {
    (void) world;
    const uint errors = zox_log_errors_count - zox_tst_errors_start;
    zox_tst_check(!errors, "[%u] errors logged", errors);
}
