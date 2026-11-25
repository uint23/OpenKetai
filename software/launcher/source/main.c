#include <stdio.h>
#include <stdlib.h>

#include <draw.h>
#include <image.h>
#include <io.h>
#include <ui.h>

static struct {
	MausFont* spleen_8x16;
} fonts = { nullptr };

enum { TEXT_STATUS };
static Text texts[] = {
	[TEXT_STATUS] = {
		.text = nullptr,
		.color = COLOR_YELLOW,
		.shadow.enabled = true,
		.shadow.color = COLOR_BLACK,
		.shadow.x_offset = 2,
		.shadow.y_offset = 2,
	},
};

static Maus* ctx = nullptr;
static Image wallpaper = { 0 };

static bool running = false;

static void
draw_wallpaper(void)
{
	/* load wallpaper */
	if (!wallpaper.pixels) {
		const char* path = OPENKETAI_ROOT "/share/wallpapers/ocean_clouds.jpg";
		wallpaper = image_load(path);
		image_resize(&wallpaper, SCREEN_WIDTH, SCREEN_HEIGHT, IMAGE_FILL);
		if (!wallpaper.pixels) {
			warning("failed to load wallpaper: %s", error_string());
			return;
		}
	}

	draw_image(ctx, &wallpaper, 0, 0, COLOR_WHITE);
}

static void
handle_event(MausEvent* event)
{
	switch (event->type) {
	case MAUS_EV_CLOSE:
		running = false;
		break;

	case MAUS_EV_KEY: {
		MausKey key = event->key.key;

		/* only react to key down and repeats */
		if (!ctx->key_syms[key])
			break;

		if (key == MAUS_KEY_UP) {
			print("pressed up");
		}
		if (key == MAUS_KEY_DOWN) {
			print("pressed down");
		}
		if (key == MAUS_KEY_LEFT) {
			print("pressed left");
		}
		if (key == MAUS_KEY_RIGHT) {
			print("pressed right");
		}

		if (key == MAUS_KEY_Q) {
			print("q pressed, quitting");
			running = false;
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
		warning("unhandled event type [%d]", event->type);
	}
}

static void
run(void)
{
	MausColor statusbar_color = COLOR_BLACK;
	statusbar_color.a = 128;

	running = true;
	MausEvent event = { 0 };
	while (running)  {
		while (maus_event_poll(ctx, &event)) {
			handle_event(&event);
			if (event.type == MAUS_EV_RESIZE)
				maus_resize(ctx, SCREEN_WIDTH, SCREEN_HEIGHT);
		}
		maus_clear(ctx, COLOR_BLACK);

		draw_wallpaper();
		ui_draw_statusbar(ctx, fonts.spleen_8x16, statusbar_color,
		                  texts[TEXT_STATUS]);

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

	if (!ui_init())
		fatal("ui_init: %s", error_string());

	/* load fonts */
	const char* spleen_8x16_path = OPENKETAI_ROOT "/share/fonts/spleen-8x16.bdf";
	fonts.spleen_8x16 = maus_font_load(spleen_8x16_path);
	if (!fonts.spleen_8x16)
		fatal("failed to load font %s", spleen_8x16_path);
}

int
main(void)
{
	setup();
	run();

	ui_close();
	maus_close(ctx);

	return EXIT_SUCCESS;
}

