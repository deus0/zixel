#include "font.c"

static entity prefab_folk_words;

// a text typed out a letter at a time, in a box of its own size
static void spawn_prefabs_folk(ecs* world) {
    zox_prefab_child(prefab_text);
    zox_prefab_name("folk_words");
    zox_add(e, FolkWords);
    zox_setv(e, TargetText, 0);
    zox_setv(e, AnimateTextBegin, 0);
    zox_setv(e, AnimateTextTime, 0.03f);
    zox_setv(e, AnimateTextTimeLimits, ((float2) { 0.02f, 0.05f }));
    zox_setv(e, VoiceIndex, 0);
    zox_add(e, TextWrap);
    prefab_folk_words = e;
}
