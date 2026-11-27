#ifndef CLOCK_H
#define CLOCK_H

#include <ui.h>

void clock_draw(Tile* self, Maus* area);
bool clock_event(Tile* self, MausEvent* event);
void clock_update(Tile* self);

#endif /* CLOCK_H */

