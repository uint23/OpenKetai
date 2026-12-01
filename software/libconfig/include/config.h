#ifndef CONFIG_H
#define CONFIG_H

#include <stdbool.h>

/* config is opaque, see config.c */
typedef struct _dictionary_ Config;

/* create an empty config. returns Config on success else returns nullptr
   and sets error string */
Config* config_create(void);

/* load a config from disk. returns Config on success else returns nullptr
   and sets error string */
Config* config_load(const char* path);

/* free a Config */
void config_free(Config* config);

/* get a value of a key in specified section. returns value on success else
   returns nullptr and sets error string */
const char* config_get(const Config* config, const char* section,
                       const char* key);

/* set a value of a key in specified section. if key already has a value, it
   will be replaced. returns true on success else returns false and sets error
   string */
bool config_set(Config* config, const char* section, const char* key,
                const char* value);

/* remove a key in specified section. returns true on success else returns
   false and sets error string */
bool config_remove(Config* config, const char* section, const char* key);

/* returns number of sections on success else returns -1 and sets error string */
int config_section_count(const Config* config);

/* returns name of section at index on success else returns nullptr and sets
   error string */
const char* config_section_name(const Config* config, int index);

/* write config to disk. returns true on success else returns false and sets
   error string */
bool config_save(const Config* config, const char* path);

#endif /* CONFIG_H */

