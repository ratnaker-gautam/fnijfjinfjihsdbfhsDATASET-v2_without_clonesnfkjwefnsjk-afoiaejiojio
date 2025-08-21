//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LOG_SIZE 1024
#define MAX_LINE_SIZE 512

typedef struct {
    char *message;
    size_t length;
} log_entry_t;

typedef struct {
    log_entry_t entries[10];
    size_t num_entries;
} log_buffer_t;

void log_buffer_init(log_buffer_t *buffer) {
    buffer->num_entries = 0;
}

void log_buffer_add(log_buffer_t *buffer, const char *message) {
    size_t message_length = strlen(message);
    if (message_length > MAX_LINE_SIZE) {
        message_length = MAX_LINE_SIZE;
    }
    log_entry_t *entry = &buffer->entries[buffer->num_entries];
    entry->message = message;
    entry->length = message_length;
    buffer->num_entries++;
}

void log_buffer_print(log_buffer_t *buffer) {
    for (size_t i = 0; i < buffer->num_entries; i++) {
        printf("%s\n", buffer->entries[i].message);
    }
}

int main() {
    log_buffer_t buffer;
    log_buffer_init(&buffer);

    // Example log messages
    log_buffer_add(&buffer, "Hello, world!");
    log_buffer_add(&buffer, "This is a longer message that exceeds the line length.");
    log_buffer_add(&buffer, "This is another message that is too long.");

    // Analyze the log
    size_t longest_message = 0;
    size_t total_message_length = 0;
    for (size_t i = 0; i < buffer.num_entries; i++) {
        size_t message_length = buffer.entries[i].length;
        if (message_length > longest_message) {
            longest_message = message_length;
        }
        total_message_length += message_length;
    }

    printf("Longest message: %zu bytes\n", longest_message);
    printf("Total message length: %zu bytes\n", total_message_length);

    log_buffer_print(&buffer);

    return 0;
}