//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ERROR_TYPES 10
#define ERROR_TYPE_LENGTH 50

// Struct to hold error type and its count
typedef struct {
    char errorType[ERROR_TYPE_LENGTH];
    int count;
} ErrorCount;

void processLogFile(const char *filename);
void printSummary(ErrorCount errors[], int errorCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    processLogFile(argv[1]);
    return EXIT_SUCCESS;
}

void processLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    ErrorCount errors[MAX_ERROR_TYPES];
    int errorCount = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        // Assume errors are identified by the keyword "ERROR"
        if (strstr(line, "ERROR")) {
            char *errorMessage = strstr(line, "ERROR") + 6; // Get the message after "ERROR: "
            if (errorMessage) {
                // Strip trailing newline character
                errorMessage[strcspn(errorMessage, "\n")] = 0; 

                int found = 0;
                for (int i = 0; i < errorCount; i++) {
                    if (strcmp(errors[i].errorType, errorMessage) == 0) {
                        errors[i].count++;
                        found = 1;
                        break;
                    }
                }

                // If new error type, add it to the array
                if (!found && errorCount < MAX_ERROR_TYPES) {
                    strcpy(errors[errorCount].errorType, errorMessage);
                    errors[errorCount].count = 1;
                    errorCount++;
                }
            }
        }
    }

    fclose(file);
    printSummary(errors, errorCount);
}

void printSummary(ErrorCount errors[], int errorCount) {
    printf("Error Summary:\n");
    printf("===================================\n");
    for (int i = 0; i < errorCount; i++) {
        printf("%s: %d occurrences\n", errors[i].errorType, errors[i].count);
    }
    printf("===================================\n");
}