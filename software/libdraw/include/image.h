#ifndef IMAGE_H
#define IMAGE_H

#include <uletypes.h>

typedef struct Image Image;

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

/* load an image from path; returns an empty image on failure */
Image image_load(const char* path);

/* resize an image */
bool image_resize(Image* image, int width, int height, ImageResizeMode mode);

/* free image buffer */
void image_free(Image* image);

#endif /* IMAGE_H */

