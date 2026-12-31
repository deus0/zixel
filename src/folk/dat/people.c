#define folk_lines 3

// who they are: how large (of a player), how fast they stroll (of a player's walk), and what they say, in turn
typedef struct {
    const char* name;
    float size, pace;
    const char* lines[folk_lines];
} folk_person;

static const folk_person folk_people[] = {
    { "Old Bram", 1, 0.1f, {
        "I've lived on this hill all my life. It was generated this morning.",
        "In my day the hills were twice as tall. Different seed, you see.",
        "My brother went to find the edge of the world. That was a while ago. He's still walking." } },
    { "Pip", 0.8f, 0.3f, {
        "I can jump THREE tiles high! How many can you jump?",
        "...Three and a bit?! That's not fair, you've got longer legs!",
        "When I grow up I'm going to be four tiles tall." } },
    { "Marla", 1, 0.14f, {
        "Oh, a visitor! Quick, look like you've been working.",
        "They promised me a shovel. \"Digging is still to come\", they said.",
        "So I just stand on the dirt and think about it very hard." } },
    { "Sir Odd", 1.08f, 0.16f, {
        "Halt! None shall pass! ...Unless you'd like to. Nobody ever asks.",
        "I swore to guard this bush with my life.",
        "Between us? I think the bush can look after itself." } },
    { "Wren", 0.94f, 0.2f, {
        "Shh. Stand still and you can hear the grass being green.",
        "Every tree here has its own shape. I've named them all Kevin.",
        "Say hello to Kevin on your way down." } },
    { "Tock", 1.04f, 0.12f, {
        "You came from the left. Or the right. I have a system.",
        "I drew a map of everything! It's a wiggly line.",
        "Best map I ever made, and I've made one." } },
    { "Nan Sable", 0.9f, 0.08f, {
        "You look thin, dear. Are you eating? You're only forty-eight pixels.",
        "Take a scarf. No? They grow on some people here.",
        "Off you go, then. And land on your knees, it's better for the hair." } },
    { "Fenwick", 1.02f, 0.2f, {
        "You walked here? So did I! We should start a club.",
        "Turn around and the hills you left are still there. I checked twice.",
        "Club meets every day. It's just walking." } },
    { "Ada", 0.96f, 0.14f, {
        "I found a wall under the ground. Somebody lived here before us.",
        "All the bricks line up. Whoever it was, they were very tidy.",
        "I hope they left because they wanted to." } },
    { "Bo", 0.82f, 0.28f, {
        "There's purple rocks down there! Or green. It depends on the day.",
        "I'm not allowed to dig. Nobody is. It's not fair.",
        "If you get a shovel, tell me FIRST." } },
    { "Colonel Mild", 1.08f, 0.1f, {
        "At ease! Oh. You already were. Carry on.",
        "I've fought in no battles at all, and I won every one.",
        "The trick is to be somewhere else, and to have a nice sit down." } },
    { "Juniper", 0.94f, 0.18f, {
        "The snow only lands on the tall hills. Snob.",
        "I put moss on a rock once. It took eleven years. Worth it.",
        "Come back in spring! I'm not sure we have one." } },
    { "Mister Fold", 1.06f, 0.12f, {
        "I sell maps. This one's blank, the land wasn't there yet.",
        "It's a very good likeness of how it was before you came.",
        "No refunds, I'm afraid. No sales either." } },
    { "Old Wen", 0.9f, 0.08f, {
        "Sit a while. The road's not going anywhere. Well, it is.",
        "I used to count the hills. Then somebody kept making more.",
        "I'm up to lots." } },
};
#define folk_count (int) (sizeof(folk_people) / sizeof(*folk_people))
