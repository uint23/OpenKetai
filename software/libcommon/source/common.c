#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include <common.h>
#include <io.h>

bool
hex_to_u32(const char* hex, u32* value)
{
	require(hex && value, return false, "invalid hex arguments");

	/* skip #, 0x */
	if (hex[0] == '#')
		hex++;
	else if (hex[0] == '0' && (hex[1] == 'x' || hex[1] == 'X'))
		hex += 2;

	require(*hex, return false, "empty hex string");

	u32 n = 0;
	for (; *hex; hex++) {
		u32 digit;
		if (*hex >= '0' && *hex <= '9')
			digit = *hex - '0';
		else if (*hex >= 'a' && *hex <= 'f')
			digit = *hex - 'a' + 10;
		else if (*hex >= 'A' && *hex <= 'F')
			digit = *hex - 'A' + 10;
		else {
			set_error("invalid hex string");
			return false;
		}

		require(n <= ULE_U32_MAX >> 4, return false, "hex overflow");
		n = (n << 4) | digit;
	}

	*value = n;
	return true;
}

bool
str_to_int(const char* str, int* value)
{
	require(str && value, return false, "invalid integer arguments");

	char* end;
	errno = 0;
	long n = strtol(str, &end, 10);
	require(end != str && !*end && !errno && n >= INT_MIN && n <= INT_MAX,
	        return false, "invalid integer");

	*value = (int)n;
	return true;
}

bool
str_to_bool(const char* str, bool* value)
{
	require(str && value, return false, "invalid boolean arguments");

	bool enabled = !strcmp(str, "true");
	require(enabled || !strcmp(str, "false"), return false, "invalid boolean");
	*value = enabled;
	return true;
}
