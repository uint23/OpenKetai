#ifndef UI_H
#define UI_H

#include <maus.h>

#define STATUSBAR_HEIGHT (24)

/* draw satusbar (240x24) at top of screen buffer */
void ui_draw_statusbar(Maus* ctx, MausColor color);

/* setup ui internals
   returns true on success, false with error string on failure*/
bool ui_init(void);

/* close ui internals */
void ui_close(void);

#endif /* UI_H */

