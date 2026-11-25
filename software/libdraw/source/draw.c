#include <draw.h>
#include <maus.h>
#include <string.h>

/* TODO: where to put */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) MIN(MAX((x), (lo)), (hi))

void
draw_image(Maus* ctx, const Image* image, int x, int y, MausColor tint)
{
	if (!ctx || !ctx->bfb || !image || !image->pixels || !tint.a)
		return;

	/* visible region */
	int left   = MAX(x, 0);
	int top    = MAX(y, 0);
	int right  = MIN(x + image->width,  (int)ctx->width);
	int bottom = MIN(y + image->height, (int)ctx->height);

	if (left >= right || top >= bottom)
		return;

	bool untinted = MAUS_UNPACK_COL(tint) == 0xffffffffu;
	int count = right - left;
	for (int py = top; py < bottom; py++) {
		const u32* src = image->pixels + (size_t)(py - y) * image->width + (left - x);
		/* copy opaque, untinted rows directly */
		if (untinted) {
			int i = 0;
			while (i < count && (src[i] >> 24) == 255)
				i++;

			if (i == count) {
				memcpy(&MAUS_PIXEL_AT(ctx, left, py), src, (size_t)count * sizeof(*src));
				continue;
			}
		}

		/* modulate each channel, then draw with alpha blending */
		for (int i = 0; i < count; i++) {
			MausColor color = MAUS_PACK_COL(src[i]);

			if (!untinted)
				color = maus_color_tint(color, tint);

			maus_set_pixel(ctx, left + i, py, color);
		}
	}
}

void
draw_rectangle(Maus* ctx, int x, int y, int width, int height, MausColor color, bool fill)
{
	if (!ctx || !ctx->bfb || !color.a)
		return;

	for (int dy = 0; dy < height; dy++) {
		for (int dx = 0; dx < width; dx++) {
			if (fill || dx == 0 || dy == 0 || dx == width - 1 || dy == height - 1)
				maus_set_pixel(ctx, x + dx, y + dy, color);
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

