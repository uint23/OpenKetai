#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include <draw.h>
#include <io.h>
#include <ui.h>

bool
ui_draw_view(Maus* ctx, View* view)
{
	if (!view) {
		set_error("view is null");
		return false;
	}

	if (!view->tiles) {
		set_error("view->tiles is null");
		return false;
	}

	int height_ptr = 0;
	for (size_t i = 0; i < view->tiles_count; i++) {
		Tile* tile = &view->tiles[i];
		tile->position = height_ptr;
		tile->start = &MAUS_PIXEL_AT(ctx, 0, height_ptr);

		if (tile->height < 0) {
			set_error("tile height is negative (%d)", tile->height);
			return false;
		}

		height_ptr += tile->height;
		if (height_ptr > SCREEN_HEIGHT) {
			set_error("tile exceeds maximum screen height by %dpx",
			          height_ptr - SCREEN_HEIGHT);
			return false;
		}

		tile->draw(tile);
	}

	return true;
}

void
ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color, Text text)
{
	int height = 2 + 2 +
	             maus_get_text_height(font, "T");
	draw_rectangle(ctx, 0, 0, SCREEN_WIDTH, height, color, true);

	/* tmp: fill statusbar with ticks */
	char ticks[256] = {};
	snprintf(ticks, 256, "%"PRIu64, (uint64_t)maus_get_time_ns());
	text.text = ticks;
	draw_text(ctx, font, 3, 3, text);
}

