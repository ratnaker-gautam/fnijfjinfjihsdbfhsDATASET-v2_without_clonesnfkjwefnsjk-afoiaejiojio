//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LOG_LEN 1024
#define MAX_LINE_LEN 512
#define MAX_NUM_ENTRIES 1000

typedef struct {
    char *message;
    long int timestamp;
} log_entry_t;

typedef struct {
    log_entry_t entries[MAX_NUM_ENTRIES];
    size_t num_entries;
} log_buffer_t;

void init_log_buffer(log_buffer_t *buffer);
void add_log_entry(log_buffer_t *buffer, char *message, long int timestamp);
void print_log_entries(log_buffer_t *buffer);

int main() {
    log_buffer_t buffer;

    init_log_buffer(&buffer);

    char *messages[] = {"Message 1", "Message 2", "Message 3"};
    long int timestamps[] = {1, 2, 3};

    for (size_t i = 0; i < sizeof(messages) / sizeof(char *); i++) {
        add_log_entry(&buffer, messages[i], timestamps[i]);
    }

    print_log_entries(&buffer);

    return 0;
}

void init_log_buffer(log_buffer_t *buffer) {
    buffer->num_entries = 0;
}

void add_log_entry(log_buffer_t *buffer, char *message, long int timestamp) {
    log_entry_t entry;
    entry.message = message;
    entry.timestamp = timestamp;

    if (buffer->num_entries >= MAX_NUM_ENTRIES) {
        printf("Error: Maximum number of log entries reached\n");
        return;
    }

    buffer->entries[buffer->num_entries] = entry;
    buffer->num_entries++;
}

void print_log_entries(log_buffer_t *buffer) {
    for (size_t i = 0; i < buffer->num_entries; i++) {
        printf("%s (%ld)\n", buffer->entries[i].message, buffer->entries[i].timestamp);
    }
}