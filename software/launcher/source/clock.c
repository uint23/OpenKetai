#include <draw.h>
#include <string.h>
#include <time.h>

#include "launcher.h"
#include "clock.h"

#define INVALID_FACE "--:--"
#define INVALID_DATE "--/--/----"

static time_t gtime = {};
static struct tm* gtm = nullptr;

static char gface_buffer[] = INVALID_FACE;
static char gdate_buffer[] = INVALID_DATE;

static Text gface = {
	.text = gface_buffer,
	.color = COLOR_WHITE,
	.shadow.enabled = true,
	.shadow.color = COLOR_BLACK,
	.shadow.x_offset = 1,
	.shadow.y_offset = 1,
};
static Text gdate = {
	.text = gdate_buffer,
	.color = COLOR_PINK,
	.shadow.enabled = true,
	.shadow.color = COLOR_BLACK,
	.shadow.x_offset = 1,
	.shadow.y_offset = 1,
};

static int gface_height = 0;
static int gdate_height = 0;

static Maus gface_region = {};
static Maus gdate_region = {};

static MausFont* gfontlarge = nullptr;
static MausFont* gfontsmall = nullptr;

static constexpr int PADDING = 6;

void
clock_draw(Tile* self, Maus* area)
{
	Maus padded = draw_create_region_padded(area, PADDING, PADDING, PADDING, PADDING);
	if (!draw_create_vsplit(&padded, &gface_region, &gdate_region, gface_height))
		return;

	draw_text(&gface_region, gfontlarge, 0, 0, gface);
	draw_text(&gdate_region, gfontsmall, 0, 0, gdate);
	(void) self;
}

bool
clock_event(Tile* self, MausEvent* event)
{
	return false;
	(void) event;
	(void) self;
}

void
clock_update(Tile* self)
{
	gtime = time(nullptr);
	gtm = localtime(&gtime);

	if (gtm) {
		strftime(gface_buffer, sizeof(gface_buffer), "%H:%M", gtm);
		strftime(gdate_buffer, sizeof(gdate_buffer), "%Y/%m/%d", gtm);
	}
	else {
		memcpy(gface.text, INVALID_FACE, strlen(gface.text));
		memcpy(gdate.text, INVALID_DATE, strlen(gdate.text));
	}

	gfontlarge = fonts.spleen_32x64;
	gfontsmall = fonts.spleen_8x16;
	if (!gfontsmall || !gfontlarge)
		return;

	gface_height = maus_get_text_height(gfontlarge, gface.text) + gface.shadow.y_offset;
	gdate_height = maus_get_text_height(gfontsmall, gdate.text) + gdate.shadow.y_offset;
	self->height = gface_height + gdate_height + PADDING * 2;
}

