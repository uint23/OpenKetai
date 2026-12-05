#ifndef COMMON_H
#define COMMON_H

#include <uletypes.h>

/* a macro that evaluates the minimum of two values. arguments must not have
   side effects */
#define min(a, b) ((a) < (b) ? (a) : (b))

/* a macro that evaluates the maximum of two values. arguments must not have
   side effects */
#define max(a, b) ((a) > (b) ? (a) : (b))

/* a macro that evaluates the value restricted by the two bounds. arguments
   must not have side effects */
#define clamp(x, lo, hi) min(max((x), (lo)), (hi))

/* parse a hexadecimal color string. it can be prefixed by # or 0x.
   returns false and sets error string on failure */
bool hex_to_u32(const char* hex, u32* value);

/* parse an integer from a string. returns false and sets error string on
   failure */
bool str_to_int(const char* str, int* value);

/* parse a boolean from a string. returns false and sets error string on
   failure */
bool str_to_bool(const char* str, bool* value);

#endif /* COMMON_H */

