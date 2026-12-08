#include "logger.h"
#include <stdarg.h>
#include <time.h>

static FILE *log_stream = NULL;

void log_set_output(FILE *stream) {
    log_stream = stream;
}

static const char *level_to_string(LogLevel level) {
    switch (level) {
        case LOG_INFO:  return "INFO";
        case LOG_WARN:  return "WARN";
        case LOG_ERROR: return "ERROR";
        default:        return "UNKNOWN";
    }
}

void log_msg(LogLevel level, const char *fmt, ...) {
    FILE *out = log_stream ? log_stream : stderr;

    // Get current local time
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    char time_buf[20];
    strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", t);

    fprintf(out, "[%s] [%-5s] ", time_buf, level_to_string(level));

    va_list args;
    va_start(args, fmt);
    vfprintf(out, fmt, args);
    va_end(args);

    fprintf(out, "\n");
}

