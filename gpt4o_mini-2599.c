//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ERRORS 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char error_message[MAX_LINE_LENGTH];
    int frequency;
} ErrorRecord;

void logAnalysis(const char *filename);
void addError(ErrorRecord *records, int *count, const char *error);
void printErrors(ErrorRecord *records, int count);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    logAnalysis(argv[1]);
    return 0;
}

void logAnalysis(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    ErrorRecord errorRecords[MAX_ERRORS];
    int errorCount = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        // Simple filter for error messages
        if (strstr(line, "ERROR:") != NULL) {
            // Remove newline character from line
            line[strcspn(line, "\n")] = 0;
            addError(errorRecords, &errorCount, line);
        }
    }

    fclose(file);
    
    // Print the analyzed errors with their frequencies
    printErrors(errorRecords, errorCount);
}

void addError(ErrorRecord *records, int *count, const char *error) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(records[i].error_message, error) == 0) {
            records[i].frequency++;
            return;
        }
    }

    if (*count < MAX_ERRORS) {
        strncpy(records[*count].error_message, error, MAX_LINE_LENGTH);
        records[*count].frequency = 1;
        (*count)++;
    } else {
        fprintf(stderr, "Error array full. Unable to add new error: %s\n", error);
    }
}

void printErrors(ErrorRecord *records, int count) {
    printf("\nError Analysis Report:\n");
    printf("-----------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d occurrences\n", records[i].error_message, records[i].frequency);
    }
    printf("-----------------------\n");
}