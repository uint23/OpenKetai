#ifndef STATUS_H
#define STATUS_H

#include <ui.h>

void apps_draw(Tile* self, Maus* area);
bool apps_event(Tile* self, MausEvent* event);
void apps_update(Tile* self);

#endif /* STATUS_H */

