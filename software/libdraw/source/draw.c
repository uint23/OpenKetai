#include <maus.h>
#include <draw.h>

void
draw_rectangle(Maus* ctx, int x, int y, int width, int height, MausColor color, bool fill)
{
	u32 pixel = MAUS_UNPACK_COL(color);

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
draw_text(Maus* ctx, MausFont* font, int x, int y, Text text)
{
	if (text.shadow.enabled) {
		int shadow_x = x + text.shadow.x_offset;
		int shadow_y = y + text.shadow.y_offset;
		maus_draw_text(ctx, font, shadow_x, shadow_y, text.text, text.shadow.color);
	}
	maus_draw_text(ctx, font, x, y, text.text, text.color);
}

