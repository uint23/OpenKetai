#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include <image.h>
#include <io.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_RESIZE_IMPLEMENTATION
#include "stb_image_resize2.h"

static bool
valid_size(int width, int height)
{
	return width > 0 &&
	       height > 0 &&
	       width <= INT_MAX / 4 &&
	       (size_t)width <= SIZE_MAX / sizeof(u32) / (size_t)height;
}

Image
image_load(const char* path)
{
	int width = 0;
	int height = 0;
	unsigned char* data = path ? stbi_load(path, &width, &height, nullptr, 4) : nullptr;
	require(data, return (Image){},
	        "could not load image: %s", path ? path : "null path");

	/* convert rgba to argb */
	u32* pixels = (u32*)data;

	for (size_t i = 0; i < (size_t)width * height; i++) {
		unsigned char* p = data + i * 4;
		pixels[i] = ((u32)p[3] << 24) | ((u32)p[0] << 16) |
		            ((u32)p[1] << 8)  |  (u32)p[2];
	}

	return (Image){
		.pixels = pixels,
		.width = width,
		.height = height
	};
}

bool
image_resize(Image* image, int width, int height, ImageResizeMode mode)
{
	require(image && image->pixels, return false, "invalid image");
	require(valid_size(image->width, image->height),
	        return false, "invalid source image dimensions");
	require(valid_size(width, height),
	        return false, "invalid target dimensions: %dx%d", width, height);
	require(mode == IMAGE_FIT || mode == IMAGE_FILL || mode == IMAGE_STRETCH,
	        return false, "invalid image resize mode: %d", mode);

	int w = width;
	int h = height;
	if (mode != IMAGE_STRETCH) {
		double sx = (double)width / image->width;
		double sy = (double)height / image->height;

		double scale = mode == IMAGE_FIT ?
		                       (sx < sy ? sx : sy) :
		                       (sx > sy ? sx : sy);

		double sw = image->width * scale;
		double sh = image->height * scale;
		require(sw <= INT_MAX - 1 && sh <= INT_MAX - 1,
		        return false, "resized image is too large");

		/* round dimensions */
		w = (int)(sw + 0.5);
		if (w < 1)
			w = 1;

		h = (int)(sh + 0.5);
		if (h < 1)
			h = 1;
	}

	require(valid_size(w, h), return false, "resized image is too large");

	/* resize */
	const u32 endian = 1;
	stbir_pixel_layout layout = *(const unsigned char*)&endian ? STBIR_BGRA : STBIR_ARGB;
	u32* pixels = (u32*)stbir_resize_uint8_linear(
		(const unsigned char*)image->pixels,
		image->width, image->height, 0,
		nullptr, w, h, 0, layout
	);
	require(pixels, return false, "could not resize image");

	/* pad resized image to target dimensions */
	if (w != width || h != height) {
		u32* canvas = malloc((size_t)width * height * sizeof(*canvas));
		require(canvas, { free(pixels); return false; },
		        "could not allocate image canvas");

		for (size_t i = 0; i < (size_t)width * height; i++)
			canvas[i] = 0xff000000;

		/* overlapping region */
		int copy_w = w < width ? w : width;
		int copy_h = h < height ? h : height;

		/* centre the region */
		int src_x = (w - copy_w) / 2, src_y = (h - copy_h) / 2;
		int dst_x = (width - copy_w) / 2, dst_y = (height - copy_h) / 2;

		for (int y = 0; y < copy_h; y++) {
			u32* src = pixels + (size_t)(y + src_y) * w     + src_x;
			u32* dst = canvas + (size_t)(y + dst_y) * width + dst_x;
			size_t size = copy_w * sizeof(*canvas);
			memcpy(dst, src, size);
		}

		free(pixels);
		pixels = canvas;
	}

	/* replace original image */
	free(image->pixels);
	*image = (Image){
		.pixels = pixels,
		.width = width,
		.height = height
	};
	return true;
}

void
image_free(Image* image)
{
	if (image) {
		free(image->pixels);
		*image = (Image){};
	}
}
