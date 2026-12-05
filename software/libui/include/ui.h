#ifndef UI_H
#define UI_H

#include <draw.h>
#include <skin.h>

constexpr int UI_FILL = -1;

typedef struct View View;
typedef struct Tile Tile;

struct View {
	Tile*  tiles;
	size_t tiles_count;
};

struct Tile {
	int  height; /* pixels, or UI_FILL for the final tile */
	bool focusable;
	bool focused;

	/* this function gets called every ui_draw_view
	   area is a virtual maus area for drawing; you should not use this area
	   for anything other than drawing */
	void (*draw)(Tile* self, Maus* area);
	/* this function should get called every frame to handle events for this
	   tile. it will also only get called if it's is focused */
	bool (*event)(Tile* self, MausEvent* event);
	/* this function should get called before drawing the view */
	void (*update)(Tile* self);
};

/* get a font from the active skin. returns nullptr on failure */
/* TODO libcommon? get_skin_font_sized(Skin*, FontSize)? */
MausFont* ui_get_font(FontSize size);

/* draw satusbar to top of screen buffer
   height is automatically determined by font height */
/* TODO */
void ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color, Text text);

/* Update all tiles in a view, including hidden and unfocused tiles. */
void ui_update_view(View* view);

/* draw a view to screen buffer
   returns true on success else false and sets error string on failure*/
bool ui_draw_view(Maus* ctx, View* view);

/* focus next focusable tile */
void ui_focus_next(View* view);

/* focus previous focusable tile */
void ui_focus_previous(View* view);

/* pass events to focused tile's event handler
   returns true on success, false and sets error string on failure  */
bool ui_handle_event(View* view, MausEvent* event);

/* set the currently active skin */
void ui_set_skin(Skin* skin);

#endif /* UI_H */

