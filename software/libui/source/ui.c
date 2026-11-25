#include <stdio.h>
#include <inttypes.h>

#include <draw.h>
#include <io.h>
#include <ui.h>

void
ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color, Text text)
{
	int height = 2 + 2 +
	             maus_get_text_height(font, "T");
	draw_rectangle(ctx, 0, 0, SCREEN_WIDTH, height, color, true);

	/* tmp: fill statusbar with ticks */
	char ticks[256] = { 0 };
	snprintf(ticks, 256, "%"PRIu64, (unsigned long long)maus_get_time_ns());
	text.text = ticks;
	draw_text(ctx, font, 3, 3, text);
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

