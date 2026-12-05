#ifndef ELEMENTS_H
#define ELEMENTS_H

#include <draw.h>

#include "skin.h"

typedef struct Button Button;
typedef struct TextBox TextBox;

struct Button {
	Text     text;
	FontSize font_size;
	bool     focused;
	bool     pressed;

	struct {
		Patch normal;
		Patch focused;
		Patch pressed;
	} patches;
};

#endif /* ELEMENTS_H */

