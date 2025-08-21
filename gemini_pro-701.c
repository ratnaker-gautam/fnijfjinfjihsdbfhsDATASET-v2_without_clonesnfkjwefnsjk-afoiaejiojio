//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the log level enum
typedef enum {
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_INFO,
    LOG_LEVEL_WARNING,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_FATAL
} log_level_t;

// Define the log message struct
typedef struct {
    log_level_t level;
    char *message;
} log_message_t;

// Define the log buffer struct
typedef struct {
    log_message_t *messages;
    size_t size;
    size_t capacity;
} log_buffer_t;

// Define the log file struct
typedef struct {
    FILE *file;
    log_buffer_t buffer;
} log_file_t;

// Create a new log buffer
log_buffer_t *log_buffer_new() {
    log_buffer_t *buffer = malloc(sizeof(log_buffer_t));
    if (buffer == NULL) {
        return NULL;
    }

    buffer->messages = NULL;
    buffer->size = 0;
    buffer->capacity = 0;

    return buffer;
}

// Free a log buffer
void log_buffer_free(log_buffer_t *buffer) {
    if (buffer == NULL) {
        return;
    }

    if (buffer->messages != NULL) {
        free(buffer->messages);
    }

    free(buffer);
}

// Add a message to the log buffer
int log_buffer_add(log_buffer_t *buffer, log_level_t level, char *message) {
    if (buffer == NULL) {
        return -1;
    }

    // Check if the buffer is full
    if (buffer->size >= buffer->capacity) {
        // Double the capacity
        size_t new_capacity = buffer->capacity * 2;
        log_message_t *new_messages = realloc(buffer->messages, sizeof(log_message_t) * new_capacity);
        if (new_messages == NULL) {
            return -1;
        }

        buffer->messages = new_messages;
        buffer->capacity = new_capacity;
    }

    // Add the message
    buffer->messages[buffer->size].level = level;
    buffer->messages[buffer->size].message = strdup(message);
    buffer->size++;

    return 0;
}

// Create a new log file
log_file_t *log_file_new(char *filename) {
    log_file_t *file = malloc(sizeof(log_file_t));
    if (file == NULL) {
        return NULL;
    }

    file->file = fopen(filename, "w");
    if (file->file == NULL) {
        free(file);
        return NULL;
    }

    file->buffer = *log_buffer_new();

    return file;
}

// Free a log file
void log_file_free(log_file_t *file) {
    if (file == NULL) {
        return;
    }

    if (file->file != NULL) {
        fclose(file->file);
    }

    log_buffer_free(&file->buffer);

    free(file);
}

// Write the log buffer to a file
int log_file_write(log_file_t *file) {
    if (file == NULL) {
        return -1;
    }

    // Get the current time
    time_t now = time(NULL);
    struct tm *now_tm = localtime(&now);

    // Get the log level string
    char *log_level_string[] = {"DEBUG", "INFO", "WARNING", "ERROR", "FATAL"};

    // Write the log messages to the file
    for (size_t i = 0; i < file->buffer.size; i++) {
        fprintf(file->file, "%02d:%02d:%02d %s %s\n",
                now_tm->tm_hour, now_tm->tm_min, now_tm->tm_sec,
                log_level_string[file->buffer.messages[i].level],
                file->buffer.messages[i].message);
    }

    // Flush the file
    fflush(file->file);

    return 0;
}

// Log a message
void log_message(log_file_t *file, log_level_t level, char *message) {
    if (file == NULL) {
        return;
    }

    // Add the message to the buffer
    log_buffer_add(&file->buffer, level, message);

    // Write the buffer to the file
    log_file_write(file);
}

// Main function
int main() {
    // Create a log file
    log_file_t *file = log_file_new("log.txt");
    if (file == NULL) {
        return EXIT_FAILURE;
    }

    // Log some messages
    log_message(file, LOG_LEVEL_DEBUG, "This is a debug message");
    log_message(file, LOG_LEVEL_INFO, "This is an info message");
    log_message(file, LOG_LEVEL_WARNING, "This is a warning message");
    log_message(file, LOG_LEVEL_ERROR, "This is an error message");
    log_message(file, LOG_LEVEL_FATAL, "This is a fatal message");

    // Free the log file
    log_file_free(file);

    return EXIT_SUCCESS;
}