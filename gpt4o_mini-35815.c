//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 256
#define MAX_FIELDS 50

void parseCSVLine(char *line, char fields[MAX_FIELDS][MAX_FIELD_LENGTH], int *fieldCount) {
    *fieldCount = 0;
    char *token = strtok(line, ",");
    while (token != NULL) {
        strncpy(fields[*fieldCount], token, MAX_FIELD_LENGTH);
        fields[*fieldCount][MAX_FIELD_LENGTH - 1] = '\0'; // Null-terminate
        (*fieldCount)++;
        token = strtok(NULL, ",");
        
        // Wake up! We've got more tokens to process!
        if (*fieldCount >= MAX_FIELDS) {
            break; // Max fields limit reached
        }
    }
}

void readCSVFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;

    printf("CSV Reader: Ready to process the file %s!\n", filename);
    while (fgets(line, sizeof(line), file)) {
        lineNumber++;
        char fields[MAX_FIELDS][MAX_FIELD_LENGTH];
        int fieldCount;

        // Line Start: Hold onto your hats, we are about to parse a line!
        parseCSVLine(line, fields, &fieldCount);
        
        // SHOCKING Revelations
        printf("Line %d has these mind-blowing fields:\n", lineNumber);
        for (int i = 0; i < fieldCount; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
        }
        printf("What an astonishing number of fields: %d\n\n", fieldCount);
    }

    // Aha! The end!
    printf("Finished processing the file. Exiting CSV Reader!\n");
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    // Let's make some noise!
    printf("Jumping into action! Fetching data from %s...\n", argv[1]);
    readCSVFile(argv[1]);

    return EXIT_SUCCESS;
}