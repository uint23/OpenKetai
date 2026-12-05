#include <draw.h>
#include <io.h>

#include "launcher.h"
#include "apps.h"

/* TODO: where to put */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, lo, hi) MIN(MAX((x), (lo)), (hi))

typedef struct App App;

struct App {
	char*       title;
	const char* path;
};

static App apps[] = {
	{ "Caleasdajndar",   nullptr },
	{ "Caleasdklsjandar",   nullptr },
	{ "Caalsjlendar",   nullptr },
	{ "Calendasjar",   nullptr },
	{ "Calendar",   nullptr },
	{ "Calasdendar",   nullptr },
	{ "Calendar",   nullptr },
	{ "Calen123jdar",   nullptr },
	{ "Calen56dar",   nullptr },
	{ "Calendas ar",   nullptr },
	{ "Calendasar",   nullptr },
	{ "Calendar",   nullptr },
	{ "Calculator", nullptr },
	{ "Messages",   nullptr },
	{ "Contacts",   nullptr },
	{ "Music",      nullptr },
	{ "Settings",   nullptr },
};

static constexpr int APP_COUNT = sizeof(apps) / sizeof(*apps);
static constexpr int PADDING = 8;

static int current_focused = 0;

void
apps_draw(Tile* self, Maus* area)
{
	MausFont* font = ui_get_font(S3);
	if (!font)
		return;

	int row_height = maus_get_text_height(font, "T") + 8;
	int visible = MIN(APP_COUNT, (int)area->height / row_height);
	if (!visible)
		return;

	int scroll = CLAMP(current_focused - visible / 2,
	                   0, APP_COUNT - visible);

	int y = ((int)area->height - visible * row_height) / 2;

	Text text = {
		.shadow.enabled = true,
		.shadow.color = COLOR_BLACK,
		.shadow.x_offset = 1,
		.shadow.y_offset = 1,
	};

	for (int i = scroll; i < scroll + visible; i++, y += row_height) {
		bool focused = self->focused && i == current_focused;

		if (focused)
			draw_rectangle(area, 0, y, area->width, row_height,
			               (MausColor){64, 0, 0, 0}, true);

		text.color = focused ? COLOR_YELLOW : COLOR_WHITE;
		text.text = apps[i].title;

		draw_text(area, font, PADDING, y + 4, text);
	}
}

bool
apps_event(Tile* self, MausEvent* event)
{
	(void) self;

	if (event->type != MAUS_EV_KEY || !event->key.pressed)
		return false;

	switch (event->key.key) {
	case MAUS_KEY_UP:
		current_focused = (current_focused + APP_COUNT - 1) % APP_COUNT;
		return true;

	case MAUS_KEY_DOWN:
		current_focused = (current_focused + 1) % APP_COUNT;
		return true;

	case MAUS_KEY_ALT_R:
		print("Opening %s", apps[current_focused].title);
		return true;

	default:
		return false;
	}
}

void
apps_update(Tile* self)
{
	self->height = UI_FILL;
}
