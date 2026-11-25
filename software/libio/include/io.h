#ifndef IO_H
#define IO_H

/* set the error string */
void set_error(const char* fmt, ...);

/* get the error string */
const char* error_string(void);

/* log message to stdout */
void print(const char* fmt, ...);

/* log message and die */
[[noreturn]] void fatal(const char* fmt, ...);

/* warn message to stderr */
void warning(const char* fmt, ...);

/* log message to stdout */
void info(const char* fmt, ...);

#ifndef NDEBUG
/* log message to stdout in debug builds */
void debug(const char* fmt, ...);
#else
/* log message to stdout in debug builds */
#define debug(...) ((void)0)
#endif

#endif /* IO_H */

