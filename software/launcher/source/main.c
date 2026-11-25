#include <stdio.h>
#include <stdlib.h>

#include <draw.h>
#include <maus.h>
#include <ui.h>

static void handle_event(Maus* maus_ctx, MausEvent* event);

static bool running = false;

static void
handle_event(Maus* maus_ctx, MausEvent* event)
{
	switch (event->type) {
	case MAUS_EV_CLOSE:
		running = false;
		break;

	case MAUS_EV_KEY: {
		MausKey key = event->key.key;

		/* only react to key down and repeats */
		if (!maus_ctx->key_syms[key])
			break;

		if (key == MAUS_KEY_UP) {
			printf("pressed up\n");
		}
		if (key == MAUS_KEY_DOWN) {
			printf("pressed down\n");
		}
		if (key == MAUS_KEY_LEFT) {
			printf("pressed left\n");
		}
		if (key == MAUS_KEY_RIGHT) {
			printf("pressed right\n");
		}

		if (key == MAUS_KEY_Q)
			running = false;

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
		/* TODO: libutils */
		fprintf(stderr, "Unhandled event type [%d]\n", event->type);
	}
}

int
main(void)
{
	Maus* maus_ctx = maus_init("Launcher", 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
	if (!maus_ctx) {
		/* TODO: libutils */
		return EXIT_FAILURE;
	}

	if (!maus_create_window(maus_ctx)) {
		/* TODO: libutils */
		maus_close(maus_ctx);
		return EXIT_FAILURE;
	}

	if (!ui_init()) {
		/* TODO: libutils */
		maus_close(maus_ctx);
		return EXIT_FAILURE;
	}

	running = true;
	MausEvent event;
	while (running)  {
		while (maus_event_poll(maus_ctx, &event)) {
			handle_event(maus_ctx, &event);
			if (event.type == MAUS_EV_RESIZE)
				maus_resize(maus_ctx, SCREEN_WIDTH, SCREEN_HEIGHT);
		}
		maus_clear(maus_ctx, COLOR_BLUE);

		ui_draw_statusbar(maus_ctx, COLOR_BEIGE);

		maus_present(maus_ctx);
		maus_target_fps(maus_ctx, 10);
	}

	ui_close();
	maus_close(maus_ctx);

	return EXIT_SUCCESS;
}

