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

// the column where one lives: the flattest by its place. The middle one is close to where a player starts, to be met first
static int folk_home(lint seed, int i) {
    const int middle = folk_count / 2;
    const int place = i == middle ? (seed_of(seed, "folk side", 0) & 1 ? folk_by_start : -folk_by_start) : (i - middle) * folk_apart;
    const int strays = i == middle ? 2 : folk_strays;
    int home = place, flattest = -1;
    for (int x = place - strays; x <= place + strays; x++) {
        const int flat = folk_flat(seed, x, -1) + folk_flat(seed, x, 1);
        if (flat > flattest) {
            flattest = flat;
            home = x;
        }
    }
    return home;
}

// who lives at a home: each realm has them in another order, all of them there
static byte folk_person_at(lint seed, int home) {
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
    return order[home];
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
