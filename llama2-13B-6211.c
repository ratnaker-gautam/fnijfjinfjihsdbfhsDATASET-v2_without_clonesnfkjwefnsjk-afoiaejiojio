//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_LINE_SIZE 256

typedef struct {
    char *message;
    int severity;
} log_entry_t;

typedef struct {
    log_entry_t entries[10];
    int num_entries;
} log_buffer_t;

void log_buffer_init(log_buffer_t *buffer) {
    memset(buffer, 0, sizeof(log_buffer_t));
}

void log_buffer_add_entry(log_buffer_t *buffer, char *message, int severity) {
    if (buffer->num_entries == sizeof(buffer->entries) / sizeof(buffer->entries[0])) {
        // Buffer is full, discard the oldest entry
        buffer->num_entries--;
        memmove(&buffer->entries[1], &buffer->entries[0],
                sizeof(buffer->entries[0]) * (buffer->num_entries - 1));
    }

    buffer->entries[buffer->num_entries].message = message;
    buffer->entries[buffer->num_entries].severity = severity;
    buffer->num_entries++;
}

void log_buffer_print(log_buffer_t *buffer) {
    for (int i = 0; i < buffer->num_entries; i++) {
        printf("%d: %s\n", buffer->entries[i].severity, buffer->entries[i].message);
    }
}

int main(void) {
    log_buffer_t buffer;

    // Example log messages
    char *messages[] = {
        "Info: Starting program.",
        "Debug: Debug message.",
        "Error: Error message.",
        "Fatal: Fatal error, program terminating."
    };

    // Initialize the log buffer
    log_buffer_init(&buffer);

    // Add log messages
    for (int i = 0; i < sizeof(messages) / sizeof(messages[0]); i++) {
        log_buffer_add_entry(&buffer, messages[i], i + 1);
    }

    // Print the log buffer
    log_buffer_print(&buffer);

    return 0;
}