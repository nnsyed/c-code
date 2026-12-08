#ifndef LOGGER_H
#define LOGGER_H

#include <stdio.h>

typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} LogLevel;

// Sets the output stream (defaults to stderr if NULL)
void log_set_output(FILE *stream);

// Logs a formatted message with timestamp and severity level
void log_msg(LogLevel level, const char *fmt, ...);

#endif // LOGGER_H
