#include <draw.h>

#include "launcher.h"
#include "status.h"

void
status_draw(Tile* self, Maus* area)
{
	draw_rectangle(area, 0, 0, area->width, area->height,
	              (MausColor){128, 0, 0, 0}, true);

	Text text = {
		.text = "Hello OpenKetai",
		.color = self->focused ? COLOR_YELLOW : COLOR_WHITE,
		.shadow.enabled = true,
		.shadow.color = COLOR_BLACK,
		.shadow.x_offset = 1,
		.shadow.y_offset = 1,
	};

	draw_text(area, fonts.spleen_8x16, 0, 0, text);
}
