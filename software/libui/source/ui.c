#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include <draw.h>
#include <io.h>
#include <ui.h>

bool
ui_draw_view(Maus* ctx, View* view)
{
	if (!ctx || !ctx->bfb || !view || !view->tiles) {
		set_error("invalid view or context");
		return false;
	}

	int y = 0;

	for (size_t i = 0; i < view->tiles_count; i++) {
		Tile* tile = &view->tiles[i];

		if (tile->height < 0 ||
		    (unsigned)tile->height > ctx->height - y) {
			set_error("invalid tile height (%d)", tile->height);
			return false;
		}

		if (!tile->height)
			continue;

		Maus area = {
			.bfb = ctx->bfb + y * ctx->stride,
			.width = ctx->width,
			.height = tile->height,
			.stride = ctx->stride
		};

		y += area.height;

		if (tile->draw)
			tile->draw(tile, &area);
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

