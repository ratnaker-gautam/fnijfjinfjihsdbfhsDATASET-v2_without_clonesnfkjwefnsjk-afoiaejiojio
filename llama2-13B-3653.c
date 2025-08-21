//LLAMA2-13B DATASET v1.0 Category: System event logger ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <syslog.h>

#define MAX_LEN 1024
#define EVENT_LEVEL_DEBUG 1
#define EVENT_LEVEL_INFO 2
#define EVENT_LEVEL_WARNING 3
#define EVENT_LEVEL_ERROR 4
#define EVENT_LEVEL_FATAL 5

struct event_data {
    int level;
    char *message;
    char *file;
    int line;
};

void log_event(int level, char *message, char *file, int line) {
    struct event_data data;
    data.level = level;
    data.message = message;
    data.file = file;
    data.line = line;

    switch (level) {
        case EVENT_LEVEL_DEBUG:
            printf("Debug: %s (%s:%d)\n", message, file, line);
            break;
        case EVENT_LEVEL_INFO:
            printf("Info: %s (%s:%d)\n", message, file, line);
            break;
        case EVENT_LEVEL_WARNING:
            printf("Warning: %s (%s:%d)\n", message, file, line);
            break;
        case EVENT_LEVEL_ERROR:
            printf("Error: %s (%s:%d)\n", message, file, line);
            break;
        case EVENT_LEVEL_FATAL:
            printf("Fatal: %s (%s:%d)\n", message, file, line);
            abort();
            break;
    }
}

int main() {
    char *message = "Hello, world!";
    char *file = "main.c";
    int line = 10;

    log_event(EVENT_LEVEL_INFO, message, file, line);
    log_event(EVENT_LEVEL_DEBUG, "This is a debug message", file, line);
    log_event(EVENT_LEVEL_WARNING, "This is a warning message", file, line);
    log_event(EVENT_LEVEL_ERROR, "This is an error message", file, line);
    log_event(EVENT_LEVEL_FATAL, "This is a fatal message", file, line);

    return 0;
}