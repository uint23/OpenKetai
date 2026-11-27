#include <draw.h>
#include <io.h>
#include <math.h>
#include <limits.h>
#include <string.h>

/* TODO: where to put */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) MIN(MAX((x), (lo)), (hi))

MausColor
lerp_color(MausColor a, MausColor b, float t)
{
	return (MausColor){
		.a = a.a + (b.a - a.a) * t,
		.r = a.r + (b.r - a.r) * t,
		.g = a.g + (b.g - a.g) * t,
		.b = a.b + (b.b - a.b) * t,
	};
}

static bool
split_many(Maus* ctx, Maus* regions, const int* sizes, size_t count, bool vertical)
{
	require(ctx && ctx->bfb && regions && sizes && count,
	        return false, "invalid split arguments");
	require(ctx->width && ctx->height &&
	        ctx->width <= INT_MAX && ctx->height <= INT_MAX &&
	        ctx->stride >= ctx->width,
	        return false, "invalid buffer dimensions");

	int remaining = vertical ? ctx->height : ctx->width;
	size_t fills = 0;

	for (size_t i = 0; i < count; i++) {
		if (sizes[i] == DRAW_FILL) {
			fills++;
			continue;
		}

		require(sizes[i] > 0 && sizes[i] <= remaining,
		        return false, "invalid split size (%d)", sizes[i]);
		remaining -= sizes[i];
	}

	require(fills <= (size_t)remaining, return false,
	        "not enough space for fill regions");

	int fill_size = fills ? remaining / (int)fills : 0;
	int extra = fills ? remaining % (int)fills : 0;

	int pos = 0;
	for (size_t i = 0; i < count; i++) {
		int size = sizes[i];
		if (size == DRAW_FILL) {
			size = fill_size;
			if (extra > 0) {
				size++;
				extra--;
			}
		}

		regions[i] = vertical ?
		             draw_create_region(ctx, 0, pos, ctx->width, size) :
		             draw_create_region(ctx, pos, 0, size, ctx->height);
		pos += size;
	}

	return true;
}

Maus
draw_create_region(Maus* ctx, int x, int y, int width, int height)
{
	require(ctx && ctx->bfb, return (Maus){}, "invalid Maus context");
	require(x >= 0 && y >= 0 && width > 0 && height > 0,
	        return (Maus){}, "invalid region dimensions or position");
	require((unsigned)x < ctx->width && (unsigned)y < ctx->height &&
	        (unsigned)width <= ctx->width - x && (unsigned)height <= ctx->height - y,
	        return (Maus){}, "region exceeds buffer bounds");

	return (Maus){
		.bfb = ctx->bfb + (size_t)y * ctx->stride + x,
		.width = width,
		.height = height,
		.stride = ctx->stride
	};
}

Maus
draw_create_region_padded(Maus* ctx, int left, int right, int top, int bottom)
{
	require(ctx && ctx->bfb, return (Maus){},
	        "invalid Maus context");

	require(left >= 0 && right >= 0 && top >= 0 && bottom >= 0,
	        return (Maus){}, "negative padding");

	require((unsigned)left < ctx->width &&
	        (unsigned)right < ctx->width - left &&
	        (unsigned)top < ctx->height &&
	        (unsigned)bottom < ctx->height - top,
	        return (Maus){}, "padding exceeds buffer bounds");

	return draw_create_region(ctx, left, top,
	                          ctx->width - left - right,
	                          ctx->height - top - bottom);
}

bool
draw_create_hsplit(Maus* ctx, Maus* left, Maus* right, int width)
{
	require(ctx && left && right && left != right &&
	        width > 0 && (unsigned)width < ctx->width,
	        return false, "invalid horizontal split");

	Maus l = draw_create_region(ctx, 0, 0, width, ctx->height);
	Maus r = draw_create_region(ctx, width, 0, ctx->width - width, ctx->height);

	if (!l.bfb || !r.bfb)
		return false;

	*left = l;
	*right = r;

	return true;
}

bool
draw_create_vsplit(Maus* ctx, Maus* top, Maus* bottom, int height)
{
	require(ctx && top && bottom && top != bottom &&
	        height > 0 && (unsigned)height < ctx->height,
	        return false, "invalid vertical split");

	Maus t = draw_create_region(ctx, 0, 0, ctx->width, height);
	Maus b = draw_create_region(ctx, 0, height, ctx->width, ctx->height - height);

	if (!t.bfb || !b.bfb)
		return false;

	*top = t;
	*bottom = b;

	return true;
}

bool
draw_create_hsplit_many(Maus* ctx, Maus* regions, const int* widths, size_t count)
{
	return split_many(ctx, regions, widths, count, false);
}

bool
draw_create_vsplit_many(Maus* ctx, Maus* regions, const int* heights, size_t count)
{
	return split_many(ctx, regions, heights, count, true);
}

void
draw_get_text_center(Maus* ctx, MausFont* font, const char* text,
                 int* x, int* y)
{
	if (x)
		*x = draw_get_text_center_x(ctx, font, text);

	if (y)
		*y = draw_get_text_center_y(ctx, font, text);
}

int
draw_get_text_center_x(Maus* ctx, MausFont* font, const char* text)
{
	return ((int)ctx->width - maus_get_text_width(font, text)) / 2;
}

int
draw_get_text_center_y(Maus* ctx, MausFont* font, const char* text)
{
	return ((int)ctx->height - maus_get_text_height(font, text)) / 2;
}

void
draw_image(Maus* ctx, const Image* image, int x, int y, MausColor tint)
{
	require(ctx && ctx->bfb, return, "invalid Maus context");
	require(image && image->pixels, return, "invalid image");

	if (!tint.a)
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
	require(ctx && ctx->bfb, return, "invalid Maus context");

	if (!color.a)
		return;

	for (int dy = 0; dy < height; dy++) {
		for (int dx = 0; dx < width; dx++) {
			if (fill || dx == 0 || dy == 0 || dx == width - 1 || dy == height - 1)
				maus_set_pixel(ctx, x + dx, y + dy, color);
		}
	}
}

void
draw_rectangle_gradient(Maus* ctx, int x, int y, int width, int height,
                        Gradient gradient)
{
	if (width <= 0 || height <= 0)
		return;

	float rad = gradient.angle * 0.01745329252f;
	float dx = cosf(rad);
	float dy = sinf(rad);

	float w = (width - 1) * dx;
	float h = (height - 1) * dy;

	float min = fminf(0, w) + fminf(0, h);
	float max = fmaxf(0, w) + fmaxf(0, h);
	float range = max - min;

	for (int j = 0; j < height; j++) {
		for (int i = 0; i < width; i++) {
			float pos = (i - gradient.x_offset) * dx +
			            (j - gradient.y_offset) * dy;

			float t = range > 0 ? (pos - min) / range : 0;
			t = fminf(1.0f, fmaxf(0.0f, t));

			maus_set_pixel(ctx, x + i, y + j,
			               lerp_color(gradient.start, gradient.end, t));
		}
	}
}

void
draw_text(Maus* ctx, MausFont* font, int x, int y, Text text)
{
	if (text.text && *text.text && *text.text != ' ') {
		int bx;
		maus_get_text_bounds(font, text.text, &bx, nullptr, nullptr, nullptr);
		x -= bx;
	}

	if (text.shadow.enabled) {
		int shadow_x = x + text.shadow.x_offset;
		int shadow_y = y + text.shadow.y_offset;
		maus_draw_text(ctx, font, shadow_x, shadow_y, text.text, text.shadow.color);
	}
	maus_draw_text(ctx, font, x, y, text.text, text.color);
}

