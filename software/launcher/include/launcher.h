#ifndef LAUNCHER_H
#define LAUNCHER_H

#include <draw.h>

typedef struct {
	MausFont* spleen_8x16;
	MausFont* spleen_32x64;
} Fonts;

extern Maus* ctx;
extern Fonts fonts;

#endif /* LAUNCHER_H */

