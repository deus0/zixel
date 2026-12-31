// a line is all typed out: it's said, the next time is the next
static void folk_said_event(iter* it) {
    zox_sys_world();
    for (int i = 0; i < it->count; i++) {
        zox_sys_e();
        zox_remove(e, AnimateTextEnded);
        const entity bubble = zox_get_parent(world, e), folk = zox_valid(bubble) ? zox_get_link(world, bubble, FolkBubbleLink) : 0;
        if (zox_valid(folk)) {
            zox_setv(bubble, FolkSaid, zox_current_time);
            zox_setv(folk, Count, (zox_getv(folk, Count) + 1) % folk_lines);
        }
    }
}

static void zox_events_folk(ecs* world) {
    zox_on_add(folk_said_event, [none] zoxgame.FolkWords, [none] texts.AnimateTextEnded);
    // its letters said as they come, as a dialogue's
    zox_on_add(
        dialogue_sound_event,
        [in] texts.TargetText,
        [in] texts.TextData,
        [out] dialogues.VoiceIndex,
        [none] zoxgame.FolkWords,
        [none] texts.GlyphSpawnedDirty
    );
}
