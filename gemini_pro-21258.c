//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct {
    char *name;
    int value;
} LogEntry;

int compareLogEntry(const void *a, const void *b) {
    LogEntry *entry1 = (LogEntry *)a;
    LogEntry *entry2 = (LogEntry *)b;
    return strcmp(entry1->name, entry2->name);
}

int main() {
    // Read the log file
    FILE *file = fopen("log.txt", "r");
    if (file == NULL) {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    // Get the number of lines in the log file
    int numLines = 0;
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        numLines++;
    }
    rewind(file);

    // Create an array of log entries
    LogEntry *entries = malloc(sizeof(LogEntry) * numLines);
    if (entries == NULL) {
        perror("Error allocating memory for log entries");
        return EXIT_FAILURE;
    }

    // Parse the log file and store the entries in the array
    int i = 0;
    while (fgets(line, sizeof(line), file)) {
        char *name = strtok(line, ":");
        char *value = strtok(NULL, ":");
        entries[i].name = strdup(name);
        entries[i].value = atoi(value);
        i++;
    }
    fclose(file);

    // Sort the log entries by name
    qsort(entries, numLines, sizeof(LogEntry), compareLogEntry);

    // Calculate the mean, median, and mode of the log entries
    double mean = 0.0;
    for (i = 0; i < numLines; i++) {
        mean += entries[i].value;
    }
    mean /= numLines;

    double median = 0.0;
    if (numLines % 2 == 0) {
        median = (entries[numLines / 2 - 1].value + entries[numLines / 2].value) / 2.0;
    } else {
        median = entries[numLines / 2].value;
    }

    int mode = 0;
    int maxCount = 0;
    for (i = 0; i < numLines; i++) {
        int count = 0;
        for (int j = 0; j < numLines; j++) {
            if (entries[i].value == entries[j].value) {
                count++;
            }
        }
        if (count > maxCount) {
            maxCount = count;
            mode = entries[i].value;
        }
    }

    // Print the results
    printf("Mean: %f\n", mean);
    printf("Median: %f\n", median);
    printf("Mode: %d\n", mode);

    // Free the memory allocated for the log entries
    for (i = 0; i < numLines; i++) {
        free(entries[i].name);
    }
    free(entries);

    return EXIT_SUCCESS;
}