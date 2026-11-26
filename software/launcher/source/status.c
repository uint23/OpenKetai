#include <draw.h>

#include "launcher.h"
#include "status.h"

void
status_draw(Tile* self)
{
	int text_height = maus_get_text_height(fonts.spleen_8x16, "text");
	Text text = {
		.text = "Hello OpenKetai",
		.color = COLOR_WHITE,
		.shadow.enabled = true,
		.shadow.color = COLOR_BLACK,
		.shadow.x_offset = 1,
		.shadow.y_offset = 1,
	};

	/* origins */
	int ox = 0;
	int oy = self->position;

	if ((oy + text_height) > (self->position + self->height))
		return;

	draw_text(ctx, fonts.spleen_8x16, ox, oy, text);
}

