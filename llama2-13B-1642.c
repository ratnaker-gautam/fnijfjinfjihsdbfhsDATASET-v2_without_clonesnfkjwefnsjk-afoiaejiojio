//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>

#define MAX_LOG_LEN 1024
#define MAX_LINE_LEN 256

typedef struct {
    char *message;
    int line;
    int file;
} log_entry_t;

typedef struct {
    log_entry_t entries[10];
    int num_entries;
} log_buffer_t;

void log_buffer_init(log_buffer_t *buf) {
    memset(buf, 0, sizeof(log_buffer_t));
}

void log_buffer_add(log_buffer_t *buf, const char *message, int line, int file) {
    if (buf->num_entries >= sizeof(buf->entries) / sizeof(buf->entries[0])) {
        printf("Log buffer is full, dropping oldest entry\n");
        buf->num_entries--;
    }
    buf->entries[buf->num_entries].message = message;
    buf->entries[buf->num_entries].line = line;
    buf->entries[buf->num_entries].file = file;
    buf->num_entries++;
}

void log_buffer_print(log_buffer_t *buf) {
    int i;
    for (i = 0; i < buf->num_entries; i++) {
        printf("%d: %s\n", buf->entries[i].line, buf->entries[i].message);
    }
}

int main() {
    log_buffer_t log_buf;
    log_buffer_init(&log_buf);

    log_buffer_add(&log_buf, "Hello, world!", 1, 2);
    log_buffer_add(&log_buf, "This is a test", 3, 4);
    log_buffer_add(&log_buf, "This is another test", 5, 6);

    log_buffer_print(&log_buf);

    return 0;
}