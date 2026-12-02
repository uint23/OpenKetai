#include <patch.h>
#include <io.h>

static bool
blit(Image* dst, const Image* src)
{
	require(src->width % 3 == 0 && src->height % 3 == 0,
	        return false, "patch image must be divisible into 3x3");

	int sw = src->width / 3;
	int sh = src->height / 3;
	int cw = sw < dst->width / 2 ? sw : dst->width / 2;
	int ch = sh < dst->height / 2 ? sh : dst->height / 2;

	int widths[]  = {cw, dst->width - 2 * cw, cw};
	int heights[] = {ch, dst->height - 2 * ch, ch};

	for (int y = 0, dy = 0; y < 3; dy += heights[y++]) {
		for (int x = 0, dx = 0; x < 3; dx += widths[x++]) {
			if (!widths[x] || !heights[y])
				continue;

			if (!image_blit(dst, (Rectangle){dx, dy, widths[x], heights[y]},
			                src, (Rectangle){x * sw, y * sh, sw, sh}))
				return false;
		}
	}

	return true;
}

bool
patch_resize(Patch* patch, int width, int height)
{
	require(patch && patch->path, return false, "invalid patch");

	Image src = image_load(patch->path);
	if (!src.pixels)
		return false;

	Image dst = image_create(width, height);
	bool success = dst.pixels && blit(&dst, &src);
	image_free(&src);

	if (!success) {
		image_free(&dst);
		return false;
	}

	image_free(&patch->image);
	patch->image = dst;
	patch->width = width;
	patch->height = height;
	return true;
}

Patch
patch_init(const char* path, int width, int height)
{
	Patch patch = {.path = path};
	require(patch_resize(&patch, width, height), return (Patch){},
	        "patch_init: %s", error_string());

	return patch;
}

void
patch_free(Patch* patch)
{
	if (!patch)
		return;

	image_free(&patch->image);
	*patch = (Patch){};
}

