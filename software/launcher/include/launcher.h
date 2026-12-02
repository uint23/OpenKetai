#ifndef LAUNCHER_H
#define LAUNCHER_H

#include <draw.h>
#include <skin.h>

typedef struct {
	MausFont* spleen_8x16;
	MausFont* spleen_32x64;
} Fonts;

extern Maus* ctx;
extern Fonts fonts;
extern Skin skin;

#endif /* LAUNCHER_H */

