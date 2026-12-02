#ifndef IMAGE_H
#define IMAGE_H

#include <uletypes.h>

typedef struct Image Image;
typedef struct Rectangle Rectangle;

typedef enum {
	IMAGE_FIT,
	IMAGE_FILL,
	IMAGE_STRETCH
} ImageResizeMode;

struct Image {
	u32* pixels;
	int  width;
	int  height;
};

/* TODO libcommon? */
struct Rectangle {
	int x;
	int y;
	int width;
	int height;
};

/* create a transparent image. returns an empty image and sets error string
   on failure */
Image image_create(int width, int height);

/* load an image from path; returns an empty image on failure */
Image image_load(const char* path);

/* copy and scale a region between separate images without alpha blending.
   returns true on success else returns false and sets error string */
bool image_blit(Image* dst, Rectangle target,
                const Image* src, Rectangle source);

/* resize an image */
bool image_resize(Image* image, int width, int height, ImageResizeMode mode);

/* free image buffer */
void image_free(Image* image);

#endif /* IMAGE_H */

