#pragma once

enum LogLevel { ERROR, INFO, TRACE, DEBUG };

enum LogLevel log_level = INFO;

void trace(enum LogLevel level, const char *format, ...);
