#define folk_near 4.0f          // tiles, a player this close is faced and talked to
#define folk_leaves 6.0f        // and this far away it's left
#define folk_thinks 5           // seconds it goes one way, or stands
#define folk_there 0.1f         // of a tile, close enough to where it goes

// where one strolls to now, by its seed and the time: its own place half of the time
static float folk_goes(lint seed, float2 ground, float at) {
    const double time = zox_current_time / folk_thinks + (seed & 255) / 256.0;
    const ulong roll = (ulong) seed_of(seed, "stroll", (uint) time);
    return roll & 1 ? at : ground.x + (ground.y - ground.x) * ((roll >> 8) % 1000) / 999.0f;
}

// one strolls on its ground, a player near it's stood for and faced
//  - pushed toward its speed as a player's is, no CharacterSpeed: a crowd's push would slide it off as one comes to talk
void folk_stroll_system(iter* it) {
    zox_sys_on_begin();
    zox_sys_world();
    zox_sys_begin();
    zox_sys_in(Seed);
    zox_sys_in(FolkGround);
    zox_sys_in(ByteValue);
    zox_sys_in(Position2);
    zox_sys_in(Velocity2D);
    zox_sys_out(Acceleration2D);
    zox_sys_out(FlipX);
    for (int i = 0; i < it->count; i++) {
        zox_sys_i(Seed, seed);
        zox_sys_i(FolkGround, ground);
        zox_sys_i(ByteValue, who);
        zox_sys_i(Position2, position);
        zox_sys_i(Velocity2D, velocity);
        zox_sys_o(Acceleration2D, acceleration);
        zox_sys_o(FlipX, flip);
        float distance, wants = 0;
        const entity visitor = folk_visitor(world, position->value, &distance);
        if (visitor && distance < folk_near * zixel_tile_scale) {
            const float to = zox_getv(visitor, Position2).x - position->value.x;
            if (float_abs(to) > folk_there) {       // not back and forth as one stands in it
                flip->value = to < 0;
            }
        } else if (visitor) {
            const float to = folk_goes(seed->value, ground->value, position->value.x) - position->value.x;
            if (float_abs(to) > folk_there * zixel_tile_scale) {
                wants = to < 0 ? -1 : 1;
                flip->value = to < 0;
            }
        }
        const float speed = wants * folk_people[who->value].pace * walk_tiles2 * zixel_tile_scale;
        if (zox_delta_time > 0) {
            acceleration->value.x += (speed - velocity->value.x) * float_min(ground_grip2, 1 / (float) zox_delta_time);
        }
    }
    zox_sys_on_end();
} zoxd_system(folk_stroll_system);
