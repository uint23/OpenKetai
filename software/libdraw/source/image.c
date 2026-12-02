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

static bool
valid_rect(const Image* image, Rectangle rect)
{
	return image && image->pixels && valid_size(image->width, image->height) &&
	       rect.x >= 0 && rect.y >= 0 &&
	       rect.width > 0 && rect.height > 0 &&
	       rect.width <= image->width && rect.height <= image->height &&
	       rect.x <= image->width - rect.width &&
	       rect.y <= image->height - rect.height;
}

Image
image_create(int width, int height)
{
	require(valid_size(width, height), return (Image){},
	        "invalid image dimensions");

	u32* pixels = calloc((size_t)width * height, sizeof(u32));
	require(pixels, return (Image){}, "could not allocate image");

	return (Image){
		.pixels = pixels,
		.width = width,
		.height = height,
	};
}

Image
image_load(const char* path)
{
	int width = 0;
	int height = 0;
	unsigned char* data = path ? stbi_load(path, &width, &height, nullptr, 4) : nullptr;
	require(data, return (Image){},
	        "could not load image: %s", path ? path : "null path");
	require(valid_size(width, height), { free(data); return (Image){}; },
	        "invalid image dimensions");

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
image_blit(Image* dst, Rectangle target, const Image* src, Rectangle source)
{
	require(valid_rect(dst, target) && valid_rect(src, source),
	        return false, "invalid image region");
	require(dst->pixels != src->pixels, return false, "images must be separate");

	u32* d = dst->pixels + (size_t)target.y * dst->width + target.x;
	const u32* s = src->pixels + (size_t)source.y * src->width + source.x;

	if (source.width == target.width && source.height == target.height) {
		for (int y = 0; y < target.height; y++)
			memcpy(d + (size_t)y * dst->width,
			       s + (size_t)y * src->width, target.width * sizeof(u32));
		return true;
	}

	const u32 endian = 1;
	stbir_pixel_layout layout = *(const unsigned char*)&endian ?  STBIR_BGRA : STBIR_ARGB;

	require(stbir_resize_uint8_linear((const unsigned char*)s,
	                                  source.width, source.height, src->width * 4,
	                                  (unsigned char*)d, target.width, target.height,
	                                  dst->width * 4, layout),
	                                  return false, "could not resize image region");

	return true;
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

	Image resized = image_create(w, h);
	if (!resized.pixels)
		return false;

	if (!image_blit(&resized, (Rectangle){0, 0, w, h},
	                image, (Rectangle){0, 0, image->width, image->height})) {
		image_free(&resized);
		return false;
	}

	/* pad resized image to target dimensions */
	if (w != width || h != height) {
		Image canvas = image_create(width, height);
		if (!canvas.pixels) {
			image_free(&resized);
			return false;
		}

		for (size_t i = 0; i < (size_t)width * height; i++)
			canvas.pixels[i] = 0xff000000;

		/* overlapping region */
		int copy_w = w < width ? w : width;
		int copy_h = h < height ? h : height;

		/* centre the region */
		int src_x = (w - copy_w) / 2, src_y = (h - copy_h) / 2;
		int dst_x = (width - copy_w) / 2, dst_y = (height - copy_h) / 2;

		if (!image_blit(&canvas, (Rectangle){dst_x, dst_y, copy_w, copy_h},
		                &resized, (Rectangle){src_x, src_y, copy_w, copy_h})) {
			image_free(&canvas);
			image_free(&resized);
			return false;
		}

		image_free(&resized);
		resized = canvas;
	}

	/* replace original image */
	image_free(image);
	*image = resized;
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
