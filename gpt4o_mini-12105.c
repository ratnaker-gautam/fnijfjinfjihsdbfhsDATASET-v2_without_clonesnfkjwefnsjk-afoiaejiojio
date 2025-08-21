//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ERROR_CODES 100

typedef struct {
    char code[10];
    int count;
} ErrorCount;

// Function to trim newline character from a string
void trim_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}

// Helper function to compare error codes (for qsort)
int compare_error_counts(const void *a, const void *b) {
    return ((ErrorCount *)b)->count - ((ErrorCount *)a)->count;
}

// Function to analyze log file
void analyze_log_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    ErrorCount error_counts[MAX_ERROR_CODES] = {0};
    int error_code_index = 0;
    char line[MAX_LINE_LENGTH];

    // Read each line from the log file
    while (fgets(line, sizeof(line), file)) {
        trim_newline(line); // Remove the newline character
        if (strstr(line, "ERROR") != NULL) {
            // Extract error code from line, assuming format "ERROR: [error code]"
            char *token = strtok(line, " ");
            while (token != NULL) {
                if (strncmp(token, "ERROR:", 6) == 0) {
                    char *code = token + 7; // Move past "ERROR: "
                    // Search for the code in the error_counts array
                    int found = 0;
                    for (int i = 0; i < error_code_index; i++) {
                        if (strcmp(error_counts[i].code, code) == 0) {
                            error_counts[i].count++;
                            found = 1;
                            break;
                        }
                    }
                    // If code is not found, add it to the array
                    if (!found && error_code_index < MAX_ERROR_CODES) {
                        strcpy(error_counts[error_code_index].code, code);
                        error_counts[error_code_index].count = 1;
                        error_code_index++;
                    }
                    break; // No need to process more tokens in line
                }
                token = strtok(NULL, " ");
            }
        }
    }
    fclose(file);

    // Sort error counts in descending order
    qsort(error_counts, error_code_index, sizeof(ErrorCount), compare_error_counts);

    // Generate summary
    printf("Log Analysis Summary:\n");
    printf("======================\n");
    for (int i = 0; i < error_code_index; i++) {
        printf("Error Code: %s | Occurrences: %d\n", error_counts[i].code, error_counts[i].count);
    }

    // Additional statistics
    printf("\nTotal unique error codes: %d\n", error_code_index);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    analyze_log_file(argv[1]);
    return 0;
}