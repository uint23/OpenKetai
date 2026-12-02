#ifndef SKIN_H
#define SKIN_H

#include <config.h>
#include <patch.h>

typedef struct Skin Skin;

struct Skin {
	char*   name;
	Config* config;
};

/* load a skin by directory name, or default skin if name is null. returns an
   empty skin and sets error string on failure */
Skin skin_load(const char* name);

/* get a skin property. returns null and sets error string on failure */
const char* skin_get_option(const Skin* skin, const char* section, const char* key);

/* create a patch from a skin. returns an empty patch and sets error string on
   failure */
Patch skin_create_patch(const Skin* skin, const char* element, const char* state,
                 int width, int height);

/* free a skin */
void skin_free(Skin* skin);

#endif /* SKIN_H */
