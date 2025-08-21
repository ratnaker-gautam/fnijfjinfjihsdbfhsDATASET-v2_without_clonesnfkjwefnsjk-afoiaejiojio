//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_LOG_SIZE 10240

typedef struct {
    time_t timestamp;
    char message[MAX_LOG_SIZE];
} log_entry;

typedef struct {
    int fd;
    log_entry *entries;
    int num_entries;
    int max_entries;
} log_file;

log_file *log_file_open(const char *filename) {
    log_file *lf = malloc(sizeof(log_file));
    if (!lf) {
        return NULL;
    }

    lf->fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (lf->fd < 0) {
        free(lf);
        return NULL;
    }

    lf->entries = NULL;
    lf->num_entries = 0;
    lf->max_entries = 0;

    return lf;
}

void log_file_close(log_file *lf) {
    if (lf->fd >= 0) {
        close(lf->fd);
    }
    if (lf->entries) {
        free(lf->entries);
    }
    free(lf);
}

int log_file_write(log_file *lf, const char *format, ...) {
    va_list args;
    va_start(args, format);
    int len = vsnprintf(NULL, 0, format, args);
    va_end(args);

    if (len < 0) {
        return -1;
    }

    if (lf->num_entries >= lf->max_entries) {
        lf->max_entries = lf->max_entries ? lf->max_entries * 2 : 100;
        lf->entries = realloc(lf->entries, lf->max_entries * sizeof(log_entry));
        if (!lf->entries) {
            return -1;
        }
    }

    log_entry *entry = &lf->entries[lf->num_entries++];
    entry->timestamp = time(NULL);

    va_start(args, format);
    vsnprintf(entry->message, MAX_LOG_SIZE, format, args);
    va_end(args);

    return write(lf->fd, entry, sizeof(log_entry));
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_file *lf = log_file_open(argv[1]);
    if (!lf) {
        fprintf(stderr, "Error opening log file %s\n", argv[1]);
        return 1;
    }

    log_file_write(lf, "System started");
    log_file_write(lf, "Event: %s", "User logged in");
    log_file_write(lf, "Event: %s", "File opened");
    log_file_write(lf, "Event: %s", "File closed");
    log_file_write(lf, "Event: %s", "User logged out");
    log_file_write(lf, "System shutdown");

    log_file_close(lf);

    return 0;
}