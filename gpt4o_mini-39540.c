//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 10

void parseCSVLine(char *line, char *columns[], int *columnCount) {
    char *token = strtok(line, ",");
    int count = 0;

    while (token != NULL) {
        columns[count++] = token;
        token = strtok(NULL, ",");
    }
    *columnCount = count;
}

void displayColumns(char *columns[], int columnCount) {
    for (int i = 0; i < columnCount; i++) {
        printf("Column %d: %s\n", i + 1, columns[i]);
    }
}

void readCSVFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *columns[MAX_COLUMNS];
    int columnCount;

    printf("Reading CSV file: %s\n", filename);
    while (fgets(line, sizeof(line), file)) {
        // Remove trailing newline character
        line[strcspn(line, "\n")] = 0;

        parseCSVLine(line, columns, &columnCount);
        displayColumns(columns, columnCount);
        printf("\n");
    }

    fclose(file);
    printf("Finished reading CSV file: %s\n", filename);
}

void interactiveMode() {
    char filename[256];
    printf("Enter the name of the CSV file to read: ");
    scanf("%255s", filename);
    readCSVFile(filename);
}

void batchMode(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        printf("\nProcessing file: %s\n", argv[i]);
        readCSVFile(argv[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("No file provided. Entering interactive mode...\n");
        interactiveMode();
    } else {
        batchMode(argc, argv);
    }

    return 0;
}