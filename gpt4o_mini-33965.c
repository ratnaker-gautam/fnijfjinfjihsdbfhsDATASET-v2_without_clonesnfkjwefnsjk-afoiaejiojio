//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ERROR_TYPES 10
#define MAX_ERROR_LENGTH 50

typedef struct {
    char error_type[MAX_ERROR_LENGTH];
    int count;
} ErrorEntry;

void initialize_error_entries(ErrorEntry* entries, int size) {
    for (int i = 0; i < size; i++) {
        entries[i].count = 0;
        entries[i].error_type[0] = '\0';
    }
}

int find_error_index(ErrorEntry* entries, int size, const char* error_type) {
    for (int i = 0; i < size; i++) {
        if (strcmp(entries[i].error_type, error_type) == 0) {
            return i;
        }
    }
    return -1;
}

void log_analysis(const char* filename) {
    FILE* logfile = fopen(filename, "r");
    if (logfile == NULL) {
        fprintf(stderr, "Could not open log file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    ErrorEntry error_entries[MAX_ERROR_TYPES];
    initialize_error_entries(error_entries, MAX_ERROR_TYPES);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), logfile)) {
        char* error_message = strstr(line, "ERROR:");
        if (error_message) {
            error_message += 6; // Move past "ERROR: "
            char* error_type = strtok(error_message, "\n"); // Remove newline character

            if (error_type) {
                int index = find_error_index(error_entries, MAX_ERROR_TYPES, error_type);
                if (index == -1) {
                    // New error type found
                    for (int i = 0; i < MAX_ERROR_TYPES; i++) {
                        if (error_entries[i].count == 0) {
                            strcpy(error_entries[i].error_type, error_type);
                            error_entries[i].count = 1;
                            break;
                        }
                    }
                } else {
                    // Existing error type found
                    error_entries[index].count++;
                }
            }
        }
    }
    
    fclose(logfile);

    // Output the results
    printf("Log Analysis Report:\n");
    printf("---------------------\n");
    for (int i = 0; i < MAX_ERROR_TYPES; i++) {
        if (error_entries[i].count > 0) {
            printf("%s: %d occurrence(s)\n", error_entries[i].error_type, error_entries[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    log_analysis(argv[1]);
    return EXIT_SUCCESS;
}