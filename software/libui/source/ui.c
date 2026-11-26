#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include <draw.h>
#include <io.h>
#include <ui.h>

static int
find_focused(View* view)
{
	for (size_t i = 0; i < view->tiles_count; i++) {
		if (view->tiles[i].focused)
			return i;
	}

	return -1;
}

static void
focus(View* view, bool reverse)
{
	if (!view || !view->tiles || !view->tiles_count)
		return;

	size_t count = view->tiles_count;
	int focused = find_focused(view);

	size_t i = focused >= 0 ?
	           (size_t)focused :
	           (reverse ? 0 : count - 1);

	for (size_t n = 0; n < count; n++) {
		i = reverse ? (i + count - 1) % count : (i + 1) % count;

		if (!view->tiles[i].focusable)
			continue;

		if (focused >= 0)
			view->tiles[focused].focused = false;

		view->tiles[i].focused = true;
		return;
	}
}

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

void
ui_focus_next(View* view)
{
	focus(view, false);
}

void
ui_focus_previous(View* view)
{
	focus(view, true);
}

