#include <stdio.h>
#include <inttypes.h>

#include <draw.h>
#include <io.h>
#include <maus.h>
#include <ui.h>

MausFont* font = nullptr;

void
ui_draw_statusbar(Maus* ctx, MausColor color)
{
	draw_rectangle(ctx, 0, 0, SCREEN_WIDTH, STATUSBAR_HEIGHT, color, true);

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
	const char* path = OPENKETAI_ROOT "/share/fonts/spleen-8x16.bdf";
	font = maus_font_load(path);
	if (!font) {
		set_error("failed to load font %s", path);
		return false;
	}

	return true;
}

void
ui_close(void)
{
	maus_font_free(font);
}

