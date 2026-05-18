#include <stdarg.h>
#include <stdio.h>

#include "logger.h"

enum LogLevel log_level = INFO;


void trace(enum LogLevel level, const char *format, ...) {

    if (level <= log_level) {

        va_list ap;
        va_start(ap, format);
        vprintf(format, ap);
        va_end(ap);
    }
}

enum LogLevel set_log_level(enum LogLevel level) {
  enum LogLevel old_log_level = log_level;
  log_level = level;
  return old_log_level;
}

// int main()
// {
//     set_log_level(INFO);    // DEBUG
//     trace(INFO, "Info\n");
//     trace(ERROR, "Еrror, видно всегда\n");
//     trace(DEBUG, "Debug, если отлаживаемся\n");
//     trace(TRACE, "Trace, трассировка выполнения программы\n");

//     return 0;
// }
