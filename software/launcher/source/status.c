#include <draw.h>

#include "launcher.h"
#include "status.h"

char text_buffer[1024];
size_t text_current = 0;

bool
status_event(Tile* self, MausEvent* event)
{
	switch (event->type) {
	case MAUS_EV_KEY: {
		MausKey key = event->key.key;

		if (!event->key.pressed)
			return false;

		if (key >= MAUS_KEY_SPACE && key <= MAUS_KEY_TILDE) {
			if (text_current < sizeof(text_buffer) - 1) {
				text_buffer[text_current++] = (char)key;
				text_buffer[text_current] = '\0';
			}
			return true;
		}
		else if (key == MAUS_KEY_BACKSPACE) {
			if (text_current > 0)
				text_buffer[--text_current] = '\0';
			return true;
		}
		break;
	}
	default:
		break;
	}

	return false;
}

void
status_draw(Tile* self, Maus* area)
{
	draw_rectangle(area, 0, 0, area->width, area->height,
	              (MausColor){128, 0, 0, 0}, true);

	Text text_conf = {
		.text = text_buffer,
		.color = self->focused ? COLOR_YELLOW : COLOR_WHITE,
		.shadow.enabled = true,
		.shadow.color = COLOR_BLACK,
		.shadow.x_offset = 1,
		.shadow.y_offset = 1,
	};

	int x, y;
	draw_get_text_center(area, fonts.spleen_8x16, text_conf.text, &x, &y);
	draw_text(area, fonts.spleen_8x16, x, 0, text_conf);
}

