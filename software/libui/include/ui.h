#ifndef UI_H
#define UI_H

#include <maus.h>

#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 320

#define STATUSBAR_HEIGHT 24

#define COLOR_BLUE  (MausColor){255, 68,  86,  156}
#define COLOR_WHITE (MausColor){255, 255, 255, 255}
#define COLOR_BLACK (MausColor){255, 0,   0,   0  }

typedef struct ui_text ui_text;

struct ui_text {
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
void ui_draw_rectangle(Maus* ctx, int x, int y, int width, int height,
                       MausColor color, bool fill);

/* draw configured text to (x, y) */
void ui_draw_text(Maus* ctx, int x, int y, ui_text text);

/* draw satusbar (240x24) at top of screen buffer */
void ui_draw_statusbar(Maus* ctx);

/* setup ui internals
   returns true on success, false on failure*/
bool ui_init(void);

/* close ui internals */
void ui_close(void);

#endif /* UI_H */

