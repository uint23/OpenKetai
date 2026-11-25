#ifndef DRAW_H
#define DRAW_H

#include <maus.h>

#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 320

#define COLOR_BLUE  (MausColor){255, 68,  86,  156}
#define COLOR_BEIGE (MausColor){255, 255, 242, 219}
#define COLOR_WHITE (MausColor){255, 255, 255, 255}
#define COLOR_BLACK (MausColor){255, 0,   0,   0  }

typedef struct Text Text;

struct Text {
	const char* text;
	MausColor   color;

	struct {
		bool      enabled;
		MausColor color;

		int x_offset;
		int y_offset;

		/* TODO */
		float opacity;
		int   radius;
	} shadow;
};

/* draw a rectangle of `width`x`height` and color `color`. no fill will use a
   1px wireframe */
void draw_rectangle(Maus* ctx, int x, int y, int width, int height,
                    MausColor color, bool fill);

/* draw configured text to (x, y) */
void draw_text(Maus* ctx, MausFont* font, int x, int y, Text text);

#endif /* DRAW_H */

