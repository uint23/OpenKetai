#ifndef DRAW_H
#define DRAW_H

#include <maus.h>
#include <image.h>

constexpr int SCREEN_WIDTH = 240;
constexpr int SCREEN_HEIGHT = 320;

constexpr MausColor COLOR_BLUE = {255, 68,  86,  156};
constexpr MausColor COLOR_YELLOW = {255, 255, 255, 0  };
constexpr MausColor COLOR_BEIGE = {255, 255, 242, 219};
constexpr MausColor COLOR_WHITE = {255, 255, 255, 255};
constexpr MausColor COLOR_BLACK = {255, 0,   0,   0  };

typedef struct Text Text;

struct Text {
	const char* text;
	MausColor   color;

	struct {
		bool      enabled;
		MausColor color;

		int x_offset;
		int y_offset;
	} shadow;
};

/* draw an image from (x, y), modulated by tint */
void draw_image(Maus* ctx, const Image* image, int x, int y, MausColor tint);

/* draw a rectangle of from (x, y). no fill will use a 1px wireframe */
void draw_rectangle(Maus* ctx, int x, int y, int width, int height,
                    MausColor color, bool fill);

/* draw configured text from (x, y) */
void draw_text(Maus* ctx, MausFont* font, int x, int y, Text text);

#endif /* DRAW_H */

