#ifndef UI_H
#define UI_H

#include <maus.h>

#define SCREEN_WIDTH  240
#define SCREEN_HEIGHT 320

#define STATUSBAR_HEIGHT 24

#define COLOR_BLUE  (MausColor){255, 68,  86,  156}
#define COLOR_WHITE (MausColor){255, 255, 255, 255}
#define COLOR_BLACK (MausColor){255, 0,   0,   0  }

/* draw a rectangle of `width`x`height` and color `color`. no fill will use a
   1px wireframe */
void ui_draw_rectangle(Maus* ctx, int x, int y, int width, int height,
                       MausColor color, bool fill);

/* draw satusbar (240x24) at top of screen buffer */
void ui_draw_statusbar(Maus* ctx);

/* setup ui internals
   returns true on success, false on failure*/
bool ui_init(void);

/* close ui internals */
void ui_close(void);

#endif /* UI_H */

