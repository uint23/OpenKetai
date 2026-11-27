#include <draw.h>

#include "launcher.h"
#include "status.h"

void
status_draw(Tile* self, Maus* area)
{
	draw_rectangle(area, 0, 0, area->width, area->height,
	              (MausColor){128, 0, 0, 0}, true);

	Text text_conf = {
		.text = "Hello OpenKetai",
		.color = self->focused ? COLOR_YELLOW : COLOR_WHITE,
		.shadow.enabled = true,
		.shadow.color = COLOR_BLACK,
		.shadow.x_offset = 1,
		.shadow.y_offset = 1,
	};

	int x, y;
	draw_get_text_center(area, fonts.spleen_8x16, text_conf.text, &x, &y);
	draw_text(area, fonts.spleen_8x16, x, y, text_conf);
}
