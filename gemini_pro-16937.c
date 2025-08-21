//GEMINI-pro DATASET v1.0 Category: System event logger ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

// Event types
#define EVENT_TYPE_INFO    0
#define EVENT_TYPE_WARNING  1
#define EVENT_TYPE_ERROR    2
#define EVENT_TYPE_CRITICAL 3

// Event structure
typedef struct event {
    uint64_t timestamp;
    uint8_t type;
    const char *message;
} event_t;

// Event logger module
static void event_logger_init(void);
static void event_logger_log(const event_t *event);
static void event_logger_cleanup(void);

// Event logger implementation
static FILE *event_log_file = NULL;

static void event_logger_init(void) {
    event_log_file = fopen("event.log", "w");
    if (event_log_file == NULL) {
        perror("fopen");
        exit(EXIT_FAILURE);
    }
}

static void event_logger_log(const event_t *event) {
    fprintf(event_log_file, "%llu %u %s\n", event->timestamp, event->type, event->message);
}

static void event_logger_cleanup(void) {
    if (event_log_file != NULL) {
        fclose(event_log_file);
    }
}

// Example usage
int main(void) {
    event_logger_init();

    event_t event = {
        .timestamp = time(NULL),
        .type = EVENT_TYPE_INFO,
        .message = "This is an info message"
    };

    event_logger_log(&event);

    event_logger_cleanup();

    return 0;
}