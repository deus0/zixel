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
        "Mind the edge of the world. My brother went to look. He says it's just... an edge." } },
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
};
#define folk_count (int) (sizeof(folk_people) / sizeof(*folk_people))
