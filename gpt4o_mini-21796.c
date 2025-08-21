//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void printField(char *field, int fieldNum) {
    printf("Field %d: %s\n", fieldNum, field ? field : "NULL");
}

void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open CSV file");
        return;
    }
    
    char line[MAX_LINE_LENGTH];
    int lineCount = 0;

    printf("Happy CSV Reader is excited to process the file!\n");
    printf("Here comes the content of %s:\n", filename);

    while (fgets(line, sizeof(line), file)) {
        lineCount++;
        printf("\nProcessing line %d:\n", lineCount);
        
        char *fields[MAX_FIELDS];
        int fieldCount = 0;

        // Split the line by commas
        char *token = strtok(line, ",");
        while (token != NULL && fieldCount < MAX_FIELDS) {
            fields[fieldCount++] = strdup(token);
            token = strtok(NULL, ",");
        }

        // Print each field
        for (int i = 0; i < fieldCount; i++) {
            printField(fields[i], i + 1);
            free(fields[i]); // Free the duplicated field
        }
    }

    fclose(file);
    printf("\nYay! Finished reading the CSV file. Total lines read: %d\n", lineCount);
}

int main() {
    printf("Welcome to the Happy CSV Reader Program!\n");
    const char *filename = "data.csv";
    readCSV(filename);
    
    printf("Thank you for using the Happy CSV Reader! Have a wonderful day!\n");
    return 0;
}