#include <stdio.h>
#include <stdlib.h>

#include <image.h>
#include <io.h>
#include <ui.h>

#include "config.h"
#include "draw.h"
#include "launcher.h"
#include "clock.h"
#include "apps.h"

Maus* ctx = nullptr;
Fonts fonts = {};
Skin skin = {};

enum { TILE_CLOCK, TILE_APPS, TILE_LAST };
static Tile tiles[] = {
	[TILE_CLOCK] = {
		.height = 0,
		.focusable = false,
		.draw = clock_draw,
		.event = clock_event,
		.update = clock_update,
	},
	[TILE_APPS] = {
		.height = UI_FILL,
		.focusable = true,
		.focused = true,
		.draw = apps_draw,
		.event = apps_event,
		.update = apps_update,
	},
};

static Image wallpaper = {};
static bool running = false;
static View* gview = nullptr;

static void
draw_wallpaper(void)
{
	/* load wallpaper */
	if (!wallpaper.pixels) {
		const char* path = OPENKETAI_ROOT "/share/wallpapers/ocean_clouds.jpg";
		wallpaper = image_load(path);
		if (!wallpaper.pixels) {
			warning("failed to load wallpaper: %s", error_string());
			return;
		}
		if (!image_resize(&wallpaper, SCREEN_WIDTH, SCREEN_HEIGHT, IMAGE_FILL)) {
			warning("failed to resize wallpaper: %s", error_string());
			return;
		}
	}

	draw_image(ctx, &wallpaper, 0, 0, COLOR_WHITE);
}

static bool
handle_event(MausEvent* event)
{
	switch (event->type) {
	case MAUS_EV_CLOSE:
		running = false;
		return true;
		break;

	case MAUS_EV_KEY: {
		MausKey key = event->key.key;

		/* only react to key down and repeats */
		if (!ctx->key_syms[key])
			break;

		if (key == MAUS_KEY_SHIFT_R) {
			ui_focus_next(gview);
			return true;
		}
		if (key == MAUS_KEY_ENTER) {
			ui_focus_previous(gview);
			return true;
		}
		if (key == MAUS_KEY_Q) {
			print("q pressed, quitting");
			running = false;
			return true;
		}

		fflush(stdout);
	} break;

	case MAUS_EV_MOUSE_MOTION:
		break; /* annoying */

	case MAUS_EV_MOUSE_BUTTON:
	case MAUS_EV_NONE:
	case MAUS_EV_REDRAW:
	case MAUS_EV_RESIZE:
	case MAUS_EV_LAST:
	default:
		break;
	}

	return false;
}

static void
run(void)
{
	running = true;
	MausEvent event = {};
	static View view = {
		.tiles = tiles,
		.tiles_count = TILE_LAST,
	};
	gview = &view;
	while (running)  {
		while (maus_event_poll(ctx, &event)) {
			if(!handle_event(&event))
				ui_handle_event(&view, &event);
		}
		ui_update_view(&view);
		maus_clear(ctx, COLOR_WHITE);

		draw_wallpaper();
		Gradient grad = {
			.start = (MausColor){240, 0, 0, 0},
			/* .start = COLOR_BLACK, */
			.end   = (MausColor){0, 0, 0, 0},
			.angle = 90,
			.x_offset = 0,
			.y_offset = 0,
		};
		draw_rectangle_gradient(ctx, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT/2, grad);
#if 0
		/* test: resize tile heights */
		if (tiles[0].height <= 20)
			test_resize_amt = 1;
		else if (tiles[0].height >=50)
			test_resize_amt = -1;
		tiles[0].height += test_resize_amt;
#endif

		/* TODO maybe ui_set_view to support transitions */
		if (!ui_draw_view(ctx, &view))
			fatal("ui_draw_view: %s", error_string());

		maus_present(ctx);
		maus_target_fps(ctx, 60);
	}

}

static void
setup(void)
{
	ctx = maus_init("Launcher", 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!ctx)
		fatal("failed to initialise Maus context");

	if (!maus_create_window(ctx))
		fatal("failed to create Maus window");

	/* load fonts */
	const char* spleen_8x16_path = OPENKETAI_ROOT "/share/fonts/spleen-8x16.bdf";
	fonts.spleen_8x16 = maus_font_load(spleen_8x16_path);
	if (!fonts.spleen_8x16)
		fatal("failed to load font %s", spleen_8x16_path);

	const char* spleen_32x64_path = OPENKETAI_ROOT "/share/fonts/spleen-32x64.bdf";
	fonts.spleen_32x64 = maus_font_load(spleen_32x64_path);
	if (!fonts.spleen_32x64)
		fatal("failed to load font %s", spleen_32x64_path);

	/* load config */
	Config* config = config_load(OPENKETAI_CONFIG_ROOT "/launcher.ini");
	if (!config)
		warning("%s", error_string());

	const char* name = config ? config_get(config, "appearance", "skin") : nullptr;
	skin = skin_load(name);
	if (!skin.config && name) {
		warning("%s", error_string());
		skin = skin_load(nullptr);
	}
	if (!skin.config)
		warning("%s", error_string());

	config_free(config);
}

int
main(void)
{
	setup();
	run();

	image_free(&wallpaper);
	skin_free(&skin);
	maus_font_free(fonts.spleen_8x16);
	maus_font_free(fonts.spleen_32x64);
	maus_close(ctx);

	return EXIT_SUCCESS;
}

