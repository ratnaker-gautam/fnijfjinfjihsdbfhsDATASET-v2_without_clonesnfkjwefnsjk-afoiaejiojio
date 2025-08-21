//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <inttypes.h>
#include <stdbool.h>
#include <errno.h>

// Macros
#define MAX_LOG_SIZE    (1024 * 1024)
#define MAX_LOG_ENTRIES (1000)

// Structures
typedef struct {
    uint64_t timestamp;
    char message[256];
} log_entry;

typedef struct {
    char *data;
    uint64_t size;
    uint64_t entries;
} log;

// Function prototypes
log *log_create(void);
void log_destroy(log *l);
int log_load(log *l, const char *path);
int log_read_entry(log *l, uint64_t index, log_entry *entry);
int log_write_entry(log *l, log_entry *entry);

// Main function
int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage: %s <log file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a log object
    log *l = log_create();
    if (l == NULL) {
        printf("Failed to create log object\n");
        return EXIT_FAILURE;
    }

    // Load the log file
    if (log_load(l, argv[1]) < 0) {
        printf("Failed to load log file %s\n", argv[1]);
        log_destroy(l);
        return EXIT_FAILURE;
    }

    // Read the first log entry
    log_entry entry;
    if (log_read_entry(l, 0, &entry) < 0) {
        printf("Failed to read log entry 0\n");
        log_destroy(l);
        return EXIT_FAILURE;
    }

    // Print the first log entry
    printf("First log entry: %" PRIu64 " %s\n", entry.timestamp, entry.message);

    // Write a new log entry
    entry.timestamp = time(NULL);
    strcpy(entry.message, "This is a new log entry");
    if (log_write_entry(l, &entry) < 0) {
        printf("Failed to write log entry\n");
        log_destroy(l);
        return EXIT_FAILURE;
    }

    // Destroy the log object
    log_destroy(l);

    return EXIT_SUCCESS;
}

// Function definitions

// Create a new log object
log *log_create(void)
{
    log *l = malloc(sizeof(log));
    if (l == NULL) {
        return NULL;
    }

    l->data = malloc(MAX_LOG_SIZE);
    if (l->data == NULL) {
        free(l);
        return NULL;
    }

    l->size = 0;
    l->entries = 0;

    return l;
}

// Destroy a log object
void log_destroy(log *l)
{
    free(l->data);
    free(l);
}

// Load a log file into a log object
int log_load(log *l, const char *path)
{
    int fd;
    struct stat st;

    // Open the log file
    fd = open(path, O_RDONLY);
    if (fd < 0) {
        return -1;
    }

    // Get the file size
    if (fstat(fd, &st) < 0) {
        close(fd);
        return -1;
    }

    // Check if the file is too large
    if (st.st_size > MAX_LOG_SIZE) {
        close(fd);
        return -1;
    }

    // Read the log file into the buffer
    if (read(fd, l->data, st.st_size) != st.st_size) {
        close(fd);
        return -1;
    }

    // Close the log file
    close(fd);

    // Set the log size and entries
    l->size = st.st_size;
    l->entries = l->size / sizeof(log_entry);

    return 0;
}

// Read a log entry from a log object
int log_read_entry(log *l, uint64_t index, log_entry *entry)
{
    // Check if the index is valid
    if (index >= l->entries) {
        return -1;
    }

    // Copy the log entry to the buffer
    memcpy(entry, l->data + (index * sizeof(log_entry)), sizeof(log_entry));

    return 0;
}

// Write a log entry to a log object
int log_write_entry(log *l, log_entry *entry)
{
    // Check if the log is full
    if (l->size + sizeof(log_entry) > MAX_LOG_SIZE) {
        return -1;
    }

    // Copy the log entry to the buffer
    memcpy(l->data + l->size, entry, sizeof(log_entry));

    // Increase the log size and entries
    l->size += sizeof(log_entry);
    l->entries++;

    return 0;
}