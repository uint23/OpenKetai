#ifndef PATCH_H
#define PATCH_H

#include <image.h>

typedef struct Patch Patch;

struct Patch {
	int         width;
	int         height;
	char*       path;
	Image       image;
};

/* create a patch from an image and copy its path. returns patch on success
   else empty patch and sets error string */
Patch patch_init(const char* path, int width, int height);

/* reload and resize a patch. returns true on success else returns false
   and sets error string. the previous patch is kept on failure */
bool patch_resize(Patch* patch, int width, int height);

/* free patch image and reset struct */
void patch_free(Patch* patch);

#endif /* PATCH_H */
