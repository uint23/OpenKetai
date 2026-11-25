#include <maus.h>

#include "ui.h"

static void draw_rectangle(Maus* ctx, int x, int y, int width, int height, MausColor color, bool fill);

/* draw a rectangle of `width`x`height` and color `color`. no fill will use a
   1px wireframe */
static void
draw_rectangle(Maus* ctx, int x, int y, int width, int height, MausColor color, bool fill)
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

void
ui_draw_statusbar(Maus* ctx)
{
	MausColor col = {255, 0, 0, 0};
	draw_rectangle(ctx, 0, 0, SCREEN_WIDTH, STATUSBAR_HEIGHT, col, true);
}

