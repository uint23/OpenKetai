#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <io.h>
#include <skin.h>

Skin
skin_load(const char* name)
{
	if (!name)
		name = OPENKETAI_DEFAULT_SKIN;

	require(*name && !strpbrk(name, "/\\") &&
	        strcmp(name, ".") && strcmp(name, ".."),
	        return (Skin){}, "invalid skin name");

	char path[PATH_MAX];
	int n = snprintf(path, sizeof(path), OPENKETAI_SKIN_ROOT "/%s/skin.ini", name);
	require(n >= 0 && (size_t)n < sizeof(path),
	        return (Skin){}, "skin path too long");

	Skin skin = {.config = config_load(path)};
	if (!skin.config)
		return (Skin){};

	skin.name = strdup(name);
	require(skin.name, { skin_free(&skin); return (Skin){}; },
	        "failed to copy skin name");

	return skin;
}

const char*
skin_get_option(const Skin* skin, const char* section, const char* key)
{
	require(skin && skin->config, return nullptr, "invalid skin");
	return config_get(skin->config, section, key);
}

Patch
skin_create_patch(const Skin* skin, const char* element, const char* state,
           int width, int height)
{
	const char* file = skin_get_option(skin, element, state);
	if (!file)
		return (Patch){};

	char path[PATH_MAX];
	int n = snprintf(path, sizeof(path), OPENKETAI_SKIN_ROOT "/%s/%s",
	                 skin->name, file);
	require(n >= 0 && (size_t)n < sizeof(path),
	        return (Patch){}, "skin patch path too long");

	return patch_init(path, width, height);
}

void
skin_free(Skin* skin)
{
	if (!skin)
		return;

	config_free(skin->config);
	free(skin->name);
	*skin = (Skin){};
}

