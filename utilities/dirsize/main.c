#define _POSIX_C_SOURCE 200809L
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include "logger.h"

static void format_size(off_t bytes, char *buf, size_t buf_size) {
    const char *units[] = {"B", "KB", "MB", "GB"};
    int unit_idx = 0;
    double size = (double)bytes;

    while (size >= 1024.0 && unit_idx < 3) {
        size /= 1024.0;
        unit_idx++;
    }
    snprintf(buf, buf_size, "%.2f %s", size, units[unit_idx]);
}

int main(int argc, char *argv[]) {
    const char *target_dir = (argc > 1) ? argv[1] : ".";
    log_set_output(stdout);

    DIR *dir = opendir(target_dir);
    if (!dir) {
        log_msg(LOG_ERROR, "Failed to open directory '%s': %s", target_dir, strerror(errno));
        return 1;
    }

    log_msg(LOG_INFO, "Scanning directory: %s", target_dir);

    struct dirent *entry;
    off_t total_bytes = 0;
    int file_count = 0;

    while ((entry = readdir(dir)) != NULL) {
        // Skip current and parent directory entries
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }

        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s", target_dir, entry->d_name);

        struct stat st;
        if (stat(full_path, &st) == -1) {
            log_msg(LOG_WARN, "Could not stat '%s': %s", full_path, strerror(errno));
            continue;
        }

        if (S_ISREG(st.st_mode)) {
            char size_str[32];
            format_size(st.st_size, size_str, sizeof(size_str));
            printf("  %-30s %10s\n", entry->d_name, size_str);
            total_bytes += st.st_size;
            file_count++;
        }
    }

    closedir(dir);

    char total_str[32];
    format_size(total_bytes, total_str, sizeof(total_str));
    log_msg(LOG_INFO, "Done. %d regular files, total size: %s", file_count, total_str);

    return 0;
}

