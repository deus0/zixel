zox_tag(Folk);              // who lives here: which of the people it is (ByteValue), how many of its lines it's said (Count)
zoxc_byte(FolkArrived);     // a realm's: how many of its folk are there, the rest are on their way (sys/arrive.c)
zoxc_float2(FolkGround);    // the flat ground it strolls on, from x to x
zox_tag(FolkBubble);        // what one says, on a player's canvas
zox_tag(FolkBubbleLink);    // and who says it
zox_tag(FolkWords);         // its text
zox_tag(FolkTail);          // what points from it to who says it
zoxc_double(FolkSaid);      // when its line was all typed out, 0 not yet

static void zox_components_folk(ecs* world) {
    zoxd_tag(Folk);
    zoxd_byte(FolkArrived);
    zoxd_float2(FolkGround);
    zoxd_tag(FolkBubble);
    zoxd_nf_link(FolkBubbleLink);
    zoxd_tag(FolkWords);
    zoxd_tag(FolkTail);
    zoxd_double(FolkSaid);
}
