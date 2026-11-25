#ifndef UI_H
#define UI_H

#include <draw.h>

/* draw satusbar to top of screen buffer
   height is automatically determined by font height */
void ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color, Text text);

/* setup ui internals
   returns true on success, false with error string on failure*/
bool ui_init(void);

/* close ui internals */
void ui_close(void);

#endif /* UI_H */

