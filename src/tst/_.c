extern char zox_screenshot_request[256];
extern byte zox_disable_post_processing;

static void zixel_mesh_capture_setup(void) {
    zox_disable_post_processing = 1;
}

static byte zixel_mesh_capture_ready(ecs* world) {
    static byte phase;
    static int ready_frames;
    if (zox_screenshot_request[0]) {
        return 0;
    }
    if (phase == 3) {
        return 1;
    }
    if (phase == 2 && did_dispose_resources) {
        opengl_restore_resources(world);
        return 0;
    }
    zox_tst_waiting = "the visible Zixel terrain mesh";
    if (!zox_alive(local_game) || zox_getv(local_game, GameState) != zox_game_state_playing) {
        return 0;
    }
    const entity realm = zox_get_link(world, local_game, RealmLink);
    if (!zox_valid(realm)) {
        return 0;
    }
    const entity parent = zox_get_child_by_id(world, realm, zox_id(Chunk2Parent));
    const entity chunk = find_chunk2(world, parent, (int2) { -1, -1 });
    const entity mesh = chunk ? get_chunk2_mesh(world, chunk, zox_block_material_solid) : 0;
    if (!mesh) {
        zox_tst_waiting = "the terrain mesh child";
        return 0;
    }
    const entity material = zox_get_link(world, mesh, MaterialLink);
    const entity atlas = zox_get_link(world, material, MeshTextureLink);
    if (!atlas || !zox_getv(atlas, TextureGPULink) || zox_has(atlas, TextureDirty)) {
        zox_tst_waiting = "the terrain atlas upload";
        return 0;
    }
    if (!material || !zox_getv(material, MaterialGPULink)) {
        zox_tst_waiting = "the terrain material";
        return 0;
    }
    if (!zox_getv(mesh, MeshRenderCount)) {
        zox_tst_waiting = "the terrain mesh upload";
        return 0;
    }
    zox_tst_check(!zox_has(mesh, GenerateTileMesh2), "settled terrain queued extra meshing work");
    const entity follows = zox_get_link(world, dbg_player, CharacterLink), eyes = zox_get_link(world, dbg_player, CameraLink);
    if (phase == 0 && (!zox_valid(follows) || !zox_valid(eyes) || zox_get_link(world, eyes, CameraTarget) != follows)) {
        zox_tst_waiting = "the player's view";      // before it the land's seen from further off
        return 0;
    }
    if (phase == 0) {
        if (++ready_frames > 1) {
            zox_tst_profile_frame(world);
        }
        if (ready_frames < 15) {
            return 0;
        }
        zox_tst_profile_log_matching(world, "Zixel idle", "tile_mesh2");
        int vertices = 0;
        int indices = 0;
        iter children = zox_children(world, parent);
        while (zox_children_next(children)) {
            for (int i = 0; i < children.count; i++) {
                const entity child = children.entities[i];
                const entity child_mesh = zox_has(child, Chunk2) ? get_chunk2_mesh(world, child, zox_block_material_solid) : 0;
                if (child_mesh) {
                    vertices += zox_get(child_mesh, MeshVertices2D)->length;
                    indices += zox_get(child_mesh, MeshIndicies)->length;
                    zox_tst_check(!zox_has(child_mesh, GenerateTileMesh2), "idle chunk meshing remained queued");
                }
            }
        }
        const size_t bytes = vertices * (2 * sizeof(float2)) + indices * sizeof(int);
        zox_log("[tst] [metric] Zixel terrain: %i vertices, %i indices, %zu mesh bytes", vertices, indices, bytes);
        snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path("zixel_world.bmp"));
        phase++;
        return 0;
    }
    zox_tst_waiting = "the character and terrain together";
    const entity character = zox_get_link(world, dbg_player, CharacterLink);
    const entity picture = character ? zox_get_link(world, character, MeshTextureLink) : 0;     // the frame it shows
    if (!picture || !zox_getv(character, MaterialGPULink) || !zox_getv(picture, TextureGPULink)) {
        return 0;
    }
    if (phase == 1) {
        const entity camera = zox_get_link(world, dbg_player, CameraLink);
        if (!camera || zox_get_link(world, camera, CameraTarget) != character) {
            return 0;
        }
        const float2 position = { -1.0f, -1.5f };
        zox_setv(character, Position2, position);
        opengl_dispose_resources(world);
        zox_tst_check(!zox_getv(atlas, TextureGPULink) && !zox_getv(material, MaterialGPULink) &&
            !zox_getv(mesh, MeshRenderCount), "terrain GPU resources survived disposal");
        phase++;
        return 0;
    }
    snprintf(zox_screenshot_request, sizeof(zox_screenshot_request), "%s", zox_tst_path("zixel_restored.bmp"));
    phase++;
    return 0;
}

static void zixel_mesh_capture_check(ecs* world) {
    (void) world;
    int2 size;
    byte* pixels = zox_load_bmp(zox_tst_path("zixel_world.bmp"), &size);
    zox_tst_check(pixels, "the Zixel terrain capture is missing");
    if (!pixels) {
        return;
    }
    // the sky is one colour along a row, tiles never are. The low third is all ground, whoever and whatever stands on it
    int drawn = 0;
    for (int y = size.y * 2 / 3; y < size.y; y++) {
        for (int x = 1; x < size.x; x++) {
            const byte* p = zox_tst_pixel(pixels, size, x, y), *beside = zox_tst_pixel(pixels, size, x - 1, y);
            drawn += abs(p[0] - beside[0]) + abs(p[1] - beside[1]) + abs(p[2] - beside[2]) > 6;
        }
    }
    zox_tst_check(drawn > size.x * size.y / 3 / 64, "the capture showed [%i] pixels of tiles", drawn);
    free(pixels);
    pixels = zox_load_bmp(zox_tst_path("zixel_restored.bmp"), &size);
    zox_tst_check(pixels, "the restored terrain capture is missing");
    free(pixels);
}

#include "lifecycle.c"
#include "play.c"
#include "folk.c"
#include "stream.c"
#include "water.c"
#include "perf.c"

void zox_tsts_zixel(void) {
    zox_tst_add("zixel_tilemap_lifecycle", zixel_lifecycle_ready, zixel_lifecycle_check, 45);
    zox_tst_add("zixel_water", zixel_water_ready, zixel_water_check, 45);
    zox_tst_add("zixel_mesh_capture", zixel_mesh_capture_ready, zixel_mesh_capture_check, 45);
    zox_tst_set_setup("zixel_mesh_capture", zixel_mesh_capture_setup, 0);
    zox_tst_add("zixel_play", zixel_play_ready, zixel_play_check, 60);
    zox_tst_add("zixel_folk", zixel_folk_ready, zixel_folk_check, 60);
    zox_tst_add("zixel_stream", zixel_stream_ready, zixel_stream_check, 60);
    zox_tst_add("perf_zixel_pictures", zixel_perf_ready, NULL, 120);
    zox_tst_set_perf("perf_zixel_pictures");
}
