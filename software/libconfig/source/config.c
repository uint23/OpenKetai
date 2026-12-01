#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include <config.h>
#include <io.h>
#include <iniparser.h>

static constexpr int CONFIG_LINE_SIZE = 1024;

static thread_local bool parse_failed;

static int
_error(const char* fmt, ...)
{
	char error[CONFIG_LINE_SIZE];
	va_list ap;
	va_start(ap, fmt);
	int n = vsnprintf(error, sizeof(error), fmt, ap);
	va_end(ap);
	set_error("%s", error);
	parse_failed = true;
	return n;
}

static bool
make_entry(char* entry, const char* section, const char* key)
{
	require(section && key && *key && !strpbrk(section, ":[]\r\n") &&
	        !strpbrk(key, ":=;#\r\n"), return false, "invalid section or key");
	int n = snprintf(entry, CONFIG_LINE_SIZE, "%s:%s", section, key);
	require(n >= 0 && n < CONFIG_LINE_SIZE, return false, "config key too long");
	return true;
}

static bool
value_fits(const char* key, const char* value)
{
	require(value && !strpbrk(value, "\r\n"), return false, "invalid value");

	size_t len = strlen(key);
	len = (len < 30 ? 30 : len) + 5;
	for (; *value; value++, len++) {
		if (*value == '"' || *value == '\\')
			len++;
	}
	require(len < CONFIG_LINE_SIZE - 1, return false, "config line too long");
	return true;
}

Config*
config_create(void)
{
	Config* config = dictionary_new(0);
	require(config, return nullptr, "failed to allocate config");
	return config;
}

Config*
config_load(const char* path)
{
	require(path, return nullptr, "invalid config path");

	FILE* file = fopen(path, "r");
	require(file, return nullptr, "failed to open %s: %s", path, strerror(errno));

	parse_failed = false;
	iniparser_set_error_callback(_error);
	Config* config = iniparser_load_file(file, path);
	iniparser_set_error_callback(nullptr);

	if (ferror(file)) {
		set_error("failed to read %s: %s", path, strerror(errno));
		parse_failed = true;
	}
	fclose(file);

	if (parse_failed || !config) {
		if (!parse_failed)
			set_error("failed to load %s", path);
		config_free(config);
		return nullptr;
	}

	return config;
}

void
config_free(Config* config)
{
	iniparser_freedict(config);
}

const char*
config_get(const Config* config, const char* section, const char* key)
{
	require(config, return nullptr, "invalid config");
	char entry[CONFIG_LINE_SIZE];
	if (!make_entry(entry, section, key))
		return nullptr;

	const char* value = iniparser_getstring(config, entry, nullptr);
	require(value, return nullptr, "field %s not found", entry);
	return value;
}

bool
config_set(Config* config, const char* section, const char* key,
           const char* value)
{
	require(config, return false, "invalid config");
	char entry[CONFIG_LINE_SIZE];
	if (!make_entry(entry, section, key) || !value_fits(key, value))
		return false;

	if (*section && !iniparser_find_entry(config, section))
		require(iniparser_set(config, section, nullptr) == 0,
		        return false, "failed to create section %s", section);

	require(iniparser_set(config, entry, value) == 0,
	        return false, "failed to set %s", entry);
	return true;
}

bool
config_remove(Config* config, const char* section, const char* key)
{
	require(config, return false, "invalid config");
	char entry[CONFIG_LINE_SIZE];
	if (!make_entry(entry, section, key))
		return false;

	require(iniparser_find_entry(config, entry), return false,
	        "field %s not found", entry);
	iniparser_unset(config, entry);
	return true;
}

int
config_section_count(const Config* config)
{
	require(config, return -1, "invalid config");
	return iniparser_getnsec(config);
}

const char*
config_section_name(const Config* config, int index)
{
	require(config, return nullptr, "invalid config");
	const char* name = iniparser_getsecname(config, index);
	require(name, return nullptr, "invalid section index %d", index);
	return name;
}

bool
config_save(const Config* config, const char* path)
{
	require(config, return false, "invalid config");
	require(path, return false, "invalid path");

	for (size_t i = 0; i < config->size; i++) {
		const char* key = config->key[i];
		key = key ? strchr(key, ':') : nullptr;
		if (key && !value_fits(key + 1, config->val[i]))
			return false;
	}

	FILE* file = fopen(path, "w");
	require(file, return false, "failed to open %s: %s", path, strerror(errno));

	iniparser_dump_ini(config, file);

	bool failed = ferror(file);
	int result = fclose(file);
	require(!failed && result == 0, return false, "failed to write %s", path);
	return true;
}

