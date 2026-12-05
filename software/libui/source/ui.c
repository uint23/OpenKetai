#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include <draw.h>
#include <io.h>
#include <ui.h>

static Skin* gskin = nullptr;

MausFont*
ui_get_font(FontSize size)
{
	require(gskin && size >= 0 && size < FONT_SIZE_LAST,
	        return nullptr, "invalid skin or font size");
	return gskin->fonts[size];
}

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
	require(view && view->tiles, return, "invalid view");

	if (!view->tiles_count)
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

void
ui_update_view(View* view)
{
	require(view && view->tiles, return, "invalid view");

	for (size_t i = 0; i < view->tiles_count; i++) {
		Tile* tile = &view->tiles[i];

		if (tile->update)
			tile->update(tile);
	}
}

bool
ui_draw_view(Maus* ctx, View* view)
{
	require(ctx && ctx->bfb && view && view->tiles,
	        return false, "invalid view or context");

	int y = 0;

	for (size_t i = 0; i < view->tiles_count; i++) {
		Tile* tile = &view->tiles[i];

		int height = tile->height;
		if (height == UI_FILL) {
			require(i == view->tiles_count - 1, return false,
			        "UI_FILL must be the final tile");
			height = (int)ctx->height - y;
		}

		if (!height)
			continue;

		Maus area = draw_create_region(ctx, 0, y, ctx->width, height);
		if (!area.bfb)
			return false;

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

bool
ui_handle_event(View* view, MausEvent* event)
{
	require(view && view->tiles && event, return false, "invalid view or event");

	int index = find_focused(view);
	if (index < 0)
		return false;

	Tile* tile = &view->tiles[index];
	return tile->event ? tile->event(tile, event) : false;
}

void
ui_set_skin(Skin* skin)
{
	gskin = skin;
}

