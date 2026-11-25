#include <stdio.h>
#include <inttypes.h>

#include <maus.h>
#include <maus_font.h>

#include "ui.h"

MausFont* font = nullptr;

void
ui_draw_rectangle(Maus* ctx, int x, int y, int width, int height, MausColor color, bool fill)
{
	ule_u32 pixel = MAUS_UNPACK_COL(color);

	for (int dy = 0; dy < height; dy++) {
		int py = y + dy;
		if (py < 0 || py >= (int)ctx->height)
			continue;

		for (int dx = 0; dx < width; dx++) {
			int px = x + dx;
			if (px < 0 || px >= (int)ctx->width)
				continue;

			if (fill || dx == 0 || dy == 0 || dx == width - 1 || dy == height - 1)
				MAUS_PIXEL_AT(ctx, px, py) = pixel;
		}
	}
}

void ui_draw_text(Maus* ctx, int x, int y, ui_text text)
{
	if (text.shadow.enabled) {
		int shadow_x = x + text.shadow.x_offset;
		int shadow_y = y + text.shadow.y_offset;
		maus_draw_text(ctx, font, shadow_x, shadow_y, text.text, text.shadow.color);
	}
	maus_draw_text(ctx, font, x, y, text.text, text.color);
}

void
ui_draw_statusbar(Maus* ctx)
{
	MausColor col = {255, 0, 0, 0};
	ui_draw_rectangle(ctx, 0, 0, SCREEN_WIDTH, STATUSBAR_HEIGHT, col, true);

	/* tmp: fill statusbar with ticks */
	char ticks[256] = { 0 };
	snprintf(ticks, 256, "%"PRIu64, maus_get_time_ns());
	ui_text ticks_text = {
		.text = ticks,
		.color = COLOR_WHITE,
		.shadow = {
			.enabled = true,
			.color = COLOR_BLUE,
			.x_offset = 1,
			.y_offset = 1,
		},
	};
	ui_draw_text(ctx, 3, 3, ticks_text);
}

bool
ui_init(void)
{
	font = maus_font_load("assets/spleen-8x16.bdf");
	if (!font)
		return false; /* TODO: libutils */

	return true;
}

void
ui_close(void)
{
	maus_font_free(font);
}

