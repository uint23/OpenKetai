#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>

#include <draw.h>
#include <common.h>
#include <io.h>
#include <ui.h>

static Skin* gskin = nullptr;

static bool
load_text_style(const char* section, Text* text, FontSize* size)
{
	const char* font = skin_get_option(gskin, section, "font_size");
	require(font && font[0] == 's' && font[1] >= '1' &&
	        font[1] <= '6' && !font[2], return false, "invalid font size");

	u32 color, shadow;
	if (!hex_to_u32(skin_get_option(gskin, section, "text_color"), &color) ||
	    !hex_to_u32(skin_get_option(gskin, section, "shadow_color"), &shadow) ||
	    !str_to_bool(skin_get_option(gskin, section, "shadow_enabled"), &text->shadow.enabled) ||
	    !str_to_int(skin_get_option(gskin, section, "shadow_x_offset"), &text->shadow.x_offset) ||
	    !str_to_int(skin_get_option(gskin, section, "shadow_y_offset"), &text->shadow.y_offset))
		return false;

	require(color <= 0xffffff && shadow <= 0xffffff,
	        return false, "invalid RGB color");
	text->color = MAUS_PACK_COL(0xff000000u | color);
	text->shadow.color = MAUS_PACK_COL(0xff000000u | shadow);
	*size = (FontSize)(font[1] - '1');
	return true;
}

MausFont*
ui_get_font(FontSize size)
{
	require(gskin && size >= 0 && size < FONT_SIZE_LAST,
	        return nullptr, "invalid skin or font size");
	return gskin->fonts[size];
}

static int
find_focused(View* view)
{
	for (size_t i = 0; i < view->tiles_count; i++) {
		if (view->tiles[i].focused)
			return i;
	}

	return -1;
}

static void
focus(View* view, bool reverse)
{
	require(view && view->tiles, return, "invalid view");

	if (!view->tiles_count)
		return;

	size_t count = view->tiles_count;
	int focused = find_focused(view);

	size_t i = focused >= 0 ?
	           (size_t)focused :
	           (reverse ? 0 : count - 1);

	for (size_t n = 0; n < count; n++) {
		i = reverse ? (i + count - 1) % count : (i + 1) % count;

		if (!view->tiles[i].focusable)
			continue;

		if (focused >= 0)
			view->tiles[focused].focused = false;

		view->tiles[i].focused = true;
		return;
	}
}

void
ui_update_view(View* view)
{
	require(view && view->tiles, return, "invalid view");

	for (size_t i = 0; i < view->tiles_count; i++) {
		Tile* tile = &view->tiles[i];

		if (tile->update)
			tile->update(tile);
	}
}

bool
ui_draw_view(Maus* ctx, View* view)
{
	require(ctx && ctx->bfb && view && view->tiles,
	        return false, "invalid view or context");

	int y = 0;

	for (size_t i = 0; i < view->tiles_count; i++) {
		Tile* tile = &view->tiles[i];

		int height = tile->height;
		if (height == UI_FILL) {
			require(i == view->tiles_count - 1, return false,
			        "UI_FILL must be the final tile");
			height = (int)ctx->height - y;
		}

		if (!height)
			continue;

		Maus area = draw_create_region(ctx, 0, y, ctx->width, height);
		if (!area.bfb)
			return false;

		y += area.height;

		if (tile->draw)
			tile->draw(tile, &area);
	}

	return true;
}

void
ui_focus_next(View* view)
{
	focus(view, false);
}

void
ui_focus_previous(View* view)
{
	focus(view, true);
}

bool
ui_handle_event(View* view, MausEvent* event)
{
	require(view && view->tiles && event, return false, "invalid view or event");

	int index = find_focused(view);
	if (index < 0)
		return false;

	Tile* tile = &view->tiles[index];
	return tile->event ? tile->event(tile, event) : false;
}

void
ui_set_skin(Skin* skin)
{
	gskin = skin;
}

void
ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color, Text text)
{
	int height = 2 + 2 +
	             maus_get_text_height(font, "T");
	draw_rectangle(ctx, 0, 0, SCREEN_WIDTH, height, color, true);

	/* tmp: fill statusbar with ticks */
	char ticks[256] = {};
	snprintf(ticks, 256, "%"PRIu64, (uint64_t)maus_get_time_ns());
	text.text = ticks;
	draw_text(ctx, font, 3, 3, text);
}

bool
ui_create_button(Button* button, int width, int height)
{
	require(button && gskin, return false, "invalid button or skin");

	Text text = button->text;
	FontSize size;
	if (!load_text_style("button", &text, &size) ||
	    !ui_resize_button(button, width, height))
		return false;

	button->text = text;
	button->font_size = size;
	return true;
}

bool
ui_resize_button(Button* button, int width, int height)
{
	require(button && gskin, return false, "invalid button or skin");

	Button next = {};
	Patch* patches[] = {
		&next.patches.normal,
		&next.patches.focused,
		&next.patches.pressed,
	};
	const char* states[] = {"normal", "focused", "pressed"};

	for (size_t i = 0; i < sizeof(patches) / sizeof(*patches); i++) {
		*patches[i] = skin_create_patch(gskin, "button", states[i], width, height);
		if (!patches[i]->image.pixels) {
			ui_free_button(&next);
			return false;
		}
	}

	ui_free_button(button);
	button->patches = next.patches;
	return true;
}

void
ui_free_button(Button* button)
{
	if (!button)
		return;

	patch_free(&button->patches.normal);
	patch_free(&button->patches.focused);
	patch_free(&button->patches.pressed);
}

void
ui_draw_button(Maus* area, const Button* button)
{
	require(area && area->bfb && button, return, "invalid button or area");

	const Patch* patch = &button->patches.normal;
	if (button->pressed)
		patch = &button->patches.pressed;
	else if (button->focused)
		patch = &button->patches.focused;

	require(patch->image.pixels && patch->width == (int)area->width &&
	        patch->height == (int)area->height,
	        return, "invalid button patch dimensions");

	draw_image(area, &patch->image, 0, 0, COLOR_WHITE);

	/* TODO: @world the require */
	if (!button->text.text)
		return;

	MausFont* font = ui_get_font(button->font_size);
	if (!font)
		return;

	int x, y;
	draw_get_text_center(area, font, button->text.text, &x, &y);
	draw_text(area, font, x, y, button->text);
}

