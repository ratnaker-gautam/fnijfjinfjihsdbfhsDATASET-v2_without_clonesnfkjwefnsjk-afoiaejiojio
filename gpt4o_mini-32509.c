//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void displayWelcomeMessage() {
    printf("Welcome to the Gentle CSV Reader!\n");
    printf("This program will help you read and explore your CSV file in a peaceful manner.\n");
    printf("Please provide the CSV file path when prompted.\n");
}

void handleError(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
}

void trimNewline(char *str) {
    str[strcspn(str, "\n")] = '\0';
}

void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        handleError("Could not open the file.");
        return;
    }

    char line[MAX_LINE_LENGTH];
    printf("Reading data from %s...\n", filename);
    while (fgets(line, sizeof(line), file)) {
        trimNewline(line);
        char *fields[MAX_FIELDS];
        char *token;
        int fieldCount = 0;

        token = strtok(line, ",");
        while (token && fieldCount < MAX_FIELDS) {
            fields[fieldCount++] = token;
            token = strtok(NULL, ",");
        }

        printf("Row Read: ");
        for (int i = 0; i < fieldCount; i++) {
            printf("%s", fields[i]);
            if (i < fieldCount - 1) {
                printf(" | ");
            }
        }
        printf("\n");
    }

    fclose(file);
    printf("Thank you for allowing me to read your CSV file.\n");
}

int main() {
    displayWelcomeMessage();

    char filename[256];
    printf("Please enter the path to your CSV file: ");
    if (fgets(filename, sizeof(filename), stdin)) {
        trimNewline(filename);
        readCSV(filename);
    } else {
        handleError("Failed to read the file name.");
    }

    printf("Exiting the Gentle CSV Reader. Have a serene day!\n");
    return 0;
}