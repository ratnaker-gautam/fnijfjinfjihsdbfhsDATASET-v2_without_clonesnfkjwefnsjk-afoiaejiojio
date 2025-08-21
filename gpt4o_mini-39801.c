//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void printCSVHeader(char *header) {
    printf("\n✨ Here are the fields from your CSV file! ✨\n");
    printf("------------------------------------------------\n");
    printf("%s\n", header);
    printf("------------------------------------------------\n");
}

void readCSVFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "📁 Oops! Can't open the file: %s. Please make sure it exists! 🎈\n", filename);
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    int lineCount = 0;

    // Read the header line
    if (fgets(line, sizeof(line), file)) {
        printCSVHeader(line);
        lineCount++;
    }

    // Read each subsequent line
    while (fgets(line, sizeof(line), file)) {
        char *fields[MAX_FIELDS];
        char *token = strtok(line, ",");
        int fieldCount = 0;

        // Tokenize the line into fields
        while (token != NULL && fieldCount < MAX_FIELDS) {
            fields[fieldCount++] = token;
            token = strtok(NULL, ",");
        }

        // Print fields
        printf("🎉 Line %d: ", lineCount);
        for (int i = 0; i < fieldCount; i++) {
            printf("%s", fields[i]);
            if (i < fieldCount - 1) {
                printf(" | ");
            }
        }
        printf("\n");
        lineCount++;
    }

    printf("🎊 Finished reading! Total lines: %d 🎊\n", lineCount);
    fclose(file);
}

int main() {
    const char *filename = "data.csv";
    printf("🌟 Welcome to the Happy CSV Reader! 🌟\n");
    printf("I will read the file: %s\n", filename);
    
    readCSVFile(filename);

    printf("🎈 Thank you for using our CSV Reader! Have a fabulous day! 🎈\n");
    return 0;
}