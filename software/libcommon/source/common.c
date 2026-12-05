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
