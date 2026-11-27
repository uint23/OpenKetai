#include <draw.h>
#include <time.h>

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
	(void) self;
}

void
status_draw(Tile* self, Maus* area)
{
	return;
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

	MausFont* font = fonts.spleen_8x16;
	const char* greeting = "Test!";
	char clock[] = "--:--:--";
	time_t now = time(nullptr);
	struct tm* tm = localtime(&now);
	if (tm)
		strftime(clock, sizeof(clock), "%H:%M:%S", tm);

	enum { INPUT, SPACE1, CLOCK, SPACE2, GREETING, LAST };
	Maus regions[LAST];
	int side = maus_get_text_width(font, greeting) + 1;
	int clock_width = maus_get_text_width(font, clock) + 2;

	if (!draw_create_hsplit_many(area, regions, (int[]){
		[INPUT] = side,
		[SPACE1] = DRAW_FILL,
		[CLOCK] = clock_width,
		[SPACE2] = DRAW_FILL,
		[GREETING] = side,
	}, LAST))
		return;

	int x = side - maus_get_text_width(font, text_buffer) - 1;
	if (x > 0)
		x = 0;
	draw_text(&regions[INPUT], font, x, draw_get_text_center_y(&regions[INPUT], font, text_buffer), text_conf);

	text_conf.text = clock;
	text_conf.color = COLOR_WHITE;
	int y;
	draw_get_text_center(&regions[CLOCK], font, clock, &x, &y);
	draw_text(&regions[CLOCK], font, x, y, text_conf);

	text_conf.text = greeting;
	draw_get_text_center(&regions[GREETING], font, greeting, &x, &y);
	draw_text(&regions[GREETING], font, x, y, text_conf);
}

