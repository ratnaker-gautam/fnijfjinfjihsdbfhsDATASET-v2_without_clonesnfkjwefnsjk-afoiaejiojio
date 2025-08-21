//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LINES 1000

// Structure to store individual line and its occurrences
typedef struct {
    char line[MAX_LINE_LENGTH];
    int occurrences;
} LineRecord;

// Function prototypes
void processFile(const char *filename, LineRecord records[], int *lineCount);
void printReport(LineRecord records[], int lineCount);
int compare(const void *a, const void *b);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LineRecord records[MAX_LINES];
    int lineCount = 0;

    // Process the file to read lines and count occurrences
    processFile(argv[1], records, &lineCount);
    
    // Print the report of line occurrences
    printReport(records, lineCount);

    return EXIT_SUCCESS;
}

// Function to process the file, read lines, and count occurrences
void processFile(const char *filename, LineRecord records[], int *lineCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, sizeof(buffer), file)) {
        // Remove newline character at the end if it's there
        buffer[strcspn(buffer, "\n")] = 0;

        // Check if the line already exists
        int found = 0;
        for (int i = 0; i < *lineCount; i++) {
            if (strcmp(records[i].line, buffer) == 0) {
                records[i].occurrences++;
                found = 1;
                break;
            }
        }

        // If the line was not found, add it to the records
        if (!found && *lineCount < MAX_LINES) {
            strcpy(records[*lineCount].line, buffer);
            records[*lineCount].occurrences = 1;
            (*lineCount)++;
        }
    }

    fclose(file);
}

// Function to print the report of line occurrences
void printReport(LineRecord records[], int lineCount) {
    // Sort records by occurrences in descending order
    qsort(records, lineCount, sizeof(LineRecord), compare);

    printf("Line Occurrence Report:\n");
    printf("------------------------\n");
    for (int i = 0; i < lineCount; i++) {
        printf("'%s' : %d occurrences\n", records[i].line, records[i].occurrences);
    }
}

// Comparison function for qsort
int compare(const void *a, const void *b) {
    LineRecord *recordA = (LineRecord *)a;
    LineRecord *recordB = (LineRecord *)b;

    if (recordA->occurrences < recordB->occurrences) {
        return 1; // Descending order
    }
    if (recordA->occurrences > recordB->occurrences) {
        return -1; // Descending order
    }
    return 0; // Equal occurrences
}