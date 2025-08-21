//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERR_LEN 256
#define MAX_ERRORS 1000

// Struct to hold error messages and their counts
typedef struct {
    char message[MAX_ERR_LEN];
    int count;
} Error;

Error errors[MAX_ERRORS];
int total_errors = 0;

// Function to count the unique errors in the log
void countErrors(FILE *file) {
    char line[MAX_ERR_LEN];

    // Read a line from the file
    if (fgets(line, sizeof(line), file)) {
        // Remove newline character from end of line
        line[strcspn(line, "\n")] = 0;

        // Search for the error message in the existing error list
        for (int i = 0; i < total_errors; i++) {
            if (strcmp(errors[i].message, line) == 0) {
                errors[i].count++;
                break;
            }
        }

        // If the error message was not found, add it to the list
        if (total_errors < MAX_ERRORS && !strstr(line, "ERROR:")) {
            strcpy(errors[total_errors].message, line);
            errors[total_errors].count = 1;
            total_errors++;
        }

        // Recursively call the function to read the next line
        countErrors(file);
    }
}

// Function to display the error counts
void displayErrorCounts() {
    printf("Error Message Counts:\n");
    for (int i = 0; i < total_errors; i++) {
        printf("%s: %d\n", errors[i].message, errors[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Count the unique errors in the log file
    countErrors(file);
    fclose(file);

    // Display the results
    displayErrorCounts();

    return EXIT_SUCCESS;
}