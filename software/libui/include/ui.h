#ifndef UI_H
#define UI_H

#include <draw.h>

#include "elements.h"
#include "skin.h"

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

/* draw satusbar to top of screen buffer
   height is automatically determined by font height */
/* TODO */
void ui_draw_statusbar(Maus* ctx, MausFont* font, MausColor color, Text text);

/* initialise the patches in button. returns false and sets error string on
   failure if the button already initialised, it will preserve on failure */
bool ui_create_button(Button* button, int width, int height);

/* resizes button patch sizes */
bool ui_resize_button(Button* button, int width, int height);

/* free button resources */
void ui_free_button(Button* button);

/* draw a button into a region matching its patch dimensions */
void ui_draw_button(Maus* area, const Button* button);

#endif /* UI_H */

