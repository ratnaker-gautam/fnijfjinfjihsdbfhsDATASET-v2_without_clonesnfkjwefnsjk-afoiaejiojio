//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_LOG_SIZE 1024 * 1024 * 10  // 10 MB
#define MAX_LOG_ENTRIES 100000         // 100K entries

typedef struct _log_entry {
    time_t timestamp;
    char *message;
} log_entry;

typedef struct _log {
    char *path;
    FILE *file;
    size_t size;
    size_t num_entries;
    log_entry *entries;
} log;

log *log_create(const char *path) {
    log *l = malloc(sizeof(log));
    if (!l) {
        return NULL;
    }

    l->path = strdup(path);
    if (!l->path) {
        free(l);
        return NULL;
    }

    l->file = fopen(l->path, "a+");
    if (!l->file) {
        free(l->path);
        free(l);
        return NULL;
    }

    l->size = 0;
    l->num_entries = 0;
    l->entries = NULL;

    return l;
}

void log_destroy(log *l) {
    if (!l) {
        return;
    }

    free(l->path);
    fclose(l->file);
    free(l->entries);
    free(l);
}

int log_write(log *l, const char *format, ...) {
    if (!l) {
        return -1;
    }

    va_list args;
    va_start(args, format);
    int n = vfprintf(l->file, format, args);
    va_end(args);

    fflush(l->file);

    l->size += n;
    l->num_entries++;

    if (l->size > MAX_LOG_SIZE || l->num_entries > MAX_LOG_ENTRIES) {
        log_rotate(l);
    }

    return n;
}

int log_rotate(log *l) {
    if (!l) {
        return -1;
    }

    char *old_path = l->path;

    char new_path[strlen(l->path) + 5];
    sprintf(new_path, "%s.%ld", l->path, time(NULL));

    if (rename(l->path, new_path) != 0) {
        return -1;
    }

    l->path = strdup(new_path);
    if (!l->path) {
        free(old_path);
        return -1;
    }

    free(old_path);

    l->file = fopen(l->path, "a+");
    if (!l->file) {
        return -1;
    }

    l->size = 0;
    l->num_entries = 0;

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_path>\n", argv[0]);
        return -1;
    }

    const char *path = argv[1];

    log *l = log_create(path);
    if (!l) {
        fprintf(stderr, "Error creating log: %s\n", path);
        return -1;
    }

    log_write(l, "Hello, world!\n");
    log_write(l, "This is a test of the log system.\n");
    log_write(l, "Log entries are written to the file '%s'.\n", path);

    log_destroy(l);

    return 0;
}