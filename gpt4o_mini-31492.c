//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void parseCSVLine(char *line, char *fields[]) {
    char *token = strtok(line, ",");
    int index = 0;

    while (token != NULL && index < MAX_FIELDS) {
        fields[index++] = token;
        token = strtok(NULL, ",");
    }
    fields[index] = NULL; // Null-terminate the array
}

void printCSVContent(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (!file) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];

    printf("🎉 Opening the CSV file: %s 🎉\n", filename);
    printf("📋 CSV Content:\n");

    while (fgets(line, sizeof(line), file)) {
        // Remove newline character if it's there
        line[strcspn(line, "\n")] = 0;

        parseCSVLine(line, fields);

        for (int i = 0; fields[i] != NULL; i++) {
            printf("    - %s\n", fields[i]);
        }
        printf("-------------------------\n");
    }

    fclose(file);
    printf("✅ Finished reading the CSV file! ✅\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename.csv>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *csvFileName = argv[1];
    printCSVContent(csvFileName);

    return 0;
}