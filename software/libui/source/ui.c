#include <stdio.h>
#include <inttypes.h>

#include <draw.h>
#include <io.h>
#include <maus.h>
#include <ui.h>

void
ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color)
{
	int height = 2 + 2 +
	             maus_get_text_height(font, "T");
	draw_rectangle(ctx, 0, 0, SCREEN_WIDTH, height, color, true);

	/* tmp: fill statusbar with ticks */
	char ticks[256] = { 0 };
	snprintf(ticks, 256, "%"PRIu64, (unsigned long long)maus_get_time_ns());
	Text ticks_text = {
		.text = ticks,
		.color = COLOR_BLACK,
		.shadow = {
			.enabled = true,
			.color = COLOR_BLUE,
			.x_offset = 1,
			.y_offset = 1,
		},
	};
	draw_text(ctx, font, 3, 3, ticks_text);
}

bool
ui_init(void)
{
	return true;
}

void
ui_close(void)
{
	return;
}

