#ifndef UI_H
#define UI_H

#include <draw.h>

/* draw satusbar to top of screen buffer
   height is automatically determined by font height */
void ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color, Text text);


#endif /* UI_H */

