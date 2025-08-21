//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <syslog.h>

#define RENDER_WIDTH  80
#define RENDER_HEIGHT 25

#define EVENT_TYPE_ERROR   1
#define EVENT_TYPE_WARNING 2
#define EVENT_TYPE_INFO    3
#define EVENT_TYPE_DEBUG   4

char *event_type_string[] = {
    "ERROR",
    "WARNING",
    "INFO",
    "DEBUG"
};

typedef struct event_entry {
    int type;
    char *message;
} event_entry;

event_entry *event_buffer;
int event_buffer_size;
int event_buffer_index;

void init_event_log(int size) {
    event_buffer_size = size;
    event_buffer = malloc(sizeof(event_entry) * event_buffer_size);
    if (event_buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory for event buffer\n");
        exit(1);
    }
    event_buffer_index = 0;
}

void add_event(int type, char *message) {
    event_entry event;
    event.type = type;
    event.message = message;
    event_buffer[event_buffer_index] = event;
    event_buffer_index++;
    if (event_buffer_index >= event_buffer_size) {
        event_buffer_index = 0;
    }
}

void render_event_log() {
    int i, j;
    char *line;
    char buf[RENDER_WIDTH + 1];

    for (i = 0; i < RENDER_HEIGHT; i++) {
        for (j = 0; j < RENDER_WIDTH; j++) {
            buf[j] = ' ';
        }
        buf[RENDER_WIDTH] = '\0';

        line = event_buffer[event_buffer_index - i].message;
        strncpy(buf, line, RENDER_WIDTH);

        printf("%s\n", buf);
    }
}

int main() {
    int i, j;
    char buf[RENDER_WIDTH + 1];

    init_event_log(100);

    openlog("event_logger", LOG_CONS | LOG_PID, LOG_USER);

    for (i = 0; i < 100; i++) {
        syslog(LOG_ERR, "This is an error message %d", i);
        syslog(LOG_WARNING, "This is a warning message %d", i);
        syslog(LOG_INFO, "This is an info message %d", i);
        syslog(LOG_DEBUG, "This is a debug message %d", i);
    }

    closelog();

    render_event_log();

    return 0;
}