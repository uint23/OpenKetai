#ifndef DRAW_H
#define DRAW_H

#include <maus.h>
#include <image.h>

constexpr int SCREEN_WIDTH = 240;
constexpr int SCREEN_HEIGHT = 320;
constexpr int DRAW_FILL = -1;

constexpr MausColor COLOR_BLUE   = {255, 68,  86,  156};
constexpr MausColor COLOR_PINK   = {255, 255, 191, 239};
constexpr MausColor COLOR_YELLOW = {255, 255, 255, 0  };
constexpr MausColor COLOR_BEIGE  = {255, 255, 242, 219};
constexpr MausColor COLOR_WHITE  = {255, 255, 255, 255};
constexpr MausColor COLOR_BLACK  = {255, 0,   0,   0  };

typedef struct Gradient Gradient;
typedef struct Text Text;

struct Gradient {
	MausColor start;
	MausColor end;

	int   x_offset;
	int   y_offset;
	float angle;
};

struct Text {
	char*     text;
	MausColor color;

	struct {
		bool      enabled;
		MausColor color;

		int x_offset;
		int y_offset;
	} shadow;
};

/* create a virtual screen buffer region space to draw
   returns segmented Maus context if success else on failure Maus.bfb is null

   you should not use these for any purpose other than drawing */
Maus draw_create_region(Maus* ctx, int x, int y, int width, int height);

/* return a padded region by the specified paddings */
Maus draw_create_region_padded(Maus* ctx, int left, int right, int top, int bottom);

/* segment a screen buffer region and store left and right segments
   returns true if success else false on failure

   you should not use these for any purpose other than drawing */
bool draw_create_hsplit(Maus* ctx, Maus* left, Maus* right, int width);

/* segment a screen buffer buffer and store top and bottom segments
   returns true if success else false on failure

   you should not use these for any purpose other than drawing */
bool draw_create_vsplit(Maus* ctx, Maus* top, Maus* bottom, int height);

/* split a buffer to the list of regions
   width should be an integer or DRAW_FILL
   DRAW_FILL will automatically take up unused space

   regions should not be used for anything but drawing to

   returns true on success, false on failure and sets error string */
bool draw_create_hsplit_many(Maus* ctx, Maus* regions, const int* widths, size_t count);

/* split a buffer to the list of regions
   height should be an integer or DRAW_FILL
   DRAW_FILL will automatically take up unused space

   regions should not be used for anything but drawing to

   returns true on success, false on failure and sets error string */
bool draw_create_vsplit_many(Maus* ctx, Maus* regions, const int* heights, size_t count);

/* get x and y positions that center the provided text */
void draw_get_text_center(Maus* ctx, MausFont* font, const char* text, int* x, int* y);

/* get x position to horizontally center the provided text */
int draw_get_text_center_x(Maus* ctx, MausFont* font, const char* text);

/* get y position to vertically center the provided text */
int draw_get_text_center_y(Maus* ctx, MausFont* font, const char* text);

/* draw an image from (x, y), modulated by tint */
void draw_image(Maus* ctx, const Image* image, int x, int y, MausColor tint);

/* draw a rectangle of from (x, y). no fill will use a 1px wireframe */
void draw_rectangle(Maus* ctx, int x, int y, int width, int height,
                    MausColor color, bool fill);

/* draw a rectangle with a rectangle gradient */
void draw_rectangle_gradient(Maus* ctx, int x, int y, int width, int height,
                             Gradient gradient);

/* draw configured text from (x, y)

   note: x position is adjusted so no matter the glyph (except for
   space), it will start on the x position specified */
void draw_text(Maus* ctx, MausFont* font, int x, int y, Text text);

#endif /* DRAW_H */

