#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include <io.h>

#ifndef ERROR_BUFFER_SIZE
#define ERROR_BUFFER_SIZE 1024
#endif

static thread_local char error[ERROR_BUFFER_SIZE];

void
set_error(const char* fmt, ...)
{
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(error, sizeof(error), fmt, ap);
	va_end(ap);
}

const char*
error_string(void)
{
	return error;
}

#define ap_print(ap_stream, ap_prefix, ap_fmt) \
	do { \
		va_list ap; \
		va_start(ap, ap_fmt); \
		fputs(ap_prefix, ap_stream); \
		vfprintf(ap_stream, ap_fmt, ap); \
		va_end(ap); \
		fputc('\n', ap_stream); \
	} while (0)

void print(const char* fmt, ...) { ap_print(stdout, "", fmt); }
[[noreturn]] void fatal(const char* fmt, ...) { ap_print(stderr, "fatal: ", fmt); exit(EXIT_FAILURE); }
void warning(const char* fmt, ...) { ap_print(stderr, "warning: ", fmt); }
void info(const char* fmt, ...) { ap_print(stderr, "info: ", fmt); }
#ifndef NDEBUG
void debug(const char* fmt, ...) { ap_print(stderr, "debug: ", fmt); }
#endif

