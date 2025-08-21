//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void parseCSVLine(char *line, char **fields, int *count) {
    char *token;
    *count = 0;

    token = strtok(line, ",");
    while (token != NULL && *count < MAX_FIELDS) {
        fields[(*count)++] = token;
        token = strtok(NULL, ",");
    }
}

void printFields(char **fields, int count) {
    for (int i = 0; i < count; i++) {
        printf("Field %d: %s\n", i + 1, fields[i]);
    }
}

int main() {
    FILE *file = fopen("data.csv", "r");
    if (!file) {
        perror("Failed to open the file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int fieldCount;

    printf("Surprise! You've opened a CSV reader!\n");
    
    while (fgets(line, sizeof(line), file)) {
        printf("Processing line: %s", line);
        
        // Removing newline character from the line
        line[strcspn(line, "\n")] = 0;

        parseCSVLine(line, fields, &fieldCount);
        printFields(fields, fieldCount);

        printf("Done processing line!\n\n");
    }

    fclose(file);
    printf("File processing complete! All CSV lines have been enjoyed.\n");
    return EXIT_SUCCESS;
}