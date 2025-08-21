//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a log message
#define MAX_LOG_MESSAGE_SIZE 1024

// Define the structure of a log message
typedef struct log_message {
    char *timestamp;
    char *level;
    char *message;
} log_message;

// Define the structure of a log file
typedef struct log_file {
    FILE *file;
    int num_messages;
    log_message *messages;
} log_file;

// Create a new log file
log_file *new_log_file(const char *filename) {
    log_file *lf = malloc(sizeof(log_file));
    if (lf == NULL) {
        return NULL;
    }

    lf->file = fopen(filename, "r");
    if (lf->file == NULL) {
        free(lf);
        return NULL;
    }

    lf->num_messages = 0;
    lf->messages = NULL;

    return lf;
}

// Free a log file
void free_log_file(log_file *lf) {
    if (lf == NULL) {
        return;
    }

    if (lf->file != NULL) {
        fclose(lf->file);
    }

    if (lf->messages != NULL) {
        for (int i = 0; i < lf->num_messages; i++) {
            free(lf->messages[i].timestamp);
            free(lf->messages[i].level);
            free(lf->messages[i].message);
        }
        free(lf->messages);
    }

    free(lf);
}

// Read a log message from a file
int read_log_message(log_file *lf, log_message *lm) {
    char line[MAX_LOG_MESSAGE_SIZE];

    if (fgets(line, MAX_LOG_MESSAGE_SIZE, lf->file) == NULL) {
        return -1;
    }

    // Parse the timestamp
    lm->timestamp = strtok(line, " ");

    // Parse the level
    lm->level = strtok(NULL, " ");

    // Parse the message
    lm->message = strtok(NULL, "\n");

    return 0;
}

// Print a log message
void print_log_message(log_message *lm) {
    printf("%s %s %s\n", lm->timestamp, lm->level, lm->message);
}

// Main function
int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a new log file
    log_file *lf = new_log_file(argv[1]);
    if (lf == NULL) {
        fprintf(stderr, "Error: Could not open log file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Read log messages from the file
    log_message lm;
    while (read_log_message(lf, &lm) != -1) {
        // Print the log message
        print_log_message(&lm);
    }

    // Free the log file
    free_log_file(lf);

    return EXIT_SUCCESS;
}