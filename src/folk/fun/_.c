#define folk_apart 16           // tiles from one's home to the next's
#define folk_strays 5           // tiles a home is off its place, at most
#define folk_strolls 4          // tiles it goes from home, at most
#define folk_by_start 7         // tiles from where a player starts to the first one met

// how far the ground is flat from a column, one way
static int folk_flat(lint seed, int x, int way) {
    const int height = zixel_height_at(seed, x);
    int far_off = 0;
    while (far_off < folk_strolls && zixel_height_at(seed, x + way * (far_off + 1)) == height) {
        far_off++;
    }
    return far_off;
}

// the column where the one of a place lives: the flattest by it. Place 0 is close to where a player starts, to be met first
static int folk_home(lint seed, int place) {
    const int by = place ? place * folk_apart : (seed_of(seed, "folk side", 0) & 1 ? folk_by_start : -folk_by_start);
    const int strays = place ? folk_strays : 2;
    int home = by, flattest = -2;
    for (int x = by - strays; x <= by + strays; x++) {
        const int flat = zixel_is_wet(seed, x) ? -1 : folk_flat(seed, x, -1) + folk_flat(seed, x, 1);     // dry if there's any
        if (flat > flattest) {
            flattest = flat;
            home = x;
        }
    }
    return home;
}

// who lives at a place: each realm has them in another order, all of them once before the first again
static byte folk_person_at(lint seed, int place) {
    byte order[folk_count];
    for (int i = 0; i < folk_count; i++) {
        order[i] = i;
    }
    for (int i = folk_count - 1; i > 0; i--) {
        const int j = (int) ((ulong) seed_of(seed, "folk order", i) % (i + 1));
        const byte swapped = order[i];
        order[i] = order[j];
        order[j] = swapped;
    }
    return order[place - floor_div(place, folk_count) * folk_count];
}

// the nearest player's character to a place, 0 none plays
static entity folk_visitor(ecs* world, float2 at, float* distance) {
    entity prey[max_players], nearest = 0;
    const int count = get_npc2_prey(world, prey);
    *distance = FLT_MAX;
    for (int i = 0; i < count; i++) {
        const float away = float2_distance(at, zox_getv(prey[i], Position2));
        if (away < *distance) {
            *distance = away;
            nearest = prey[i];
        }
    }
    return nearest;
}
