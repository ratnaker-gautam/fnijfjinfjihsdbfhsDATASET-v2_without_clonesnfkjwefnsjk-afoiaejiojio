//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to trim whitespace from both ends of a string
char* trimwhitespace(char *str) {
    char *end;
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) return str;
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    *(end+1) = 0;
    return str;
}

// Function to read a CSV file and print its contents
void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        char *fields[MAX_FIELDS];
        int fieldCount = 0;

        char *token = strtok(line, ",");
        while (token != NULL && fieldCount < MAX_FIELDS) {
            fields[fieldCount++] = strdup(trimwhitespace(token));
            token = strtok(NULL, ",");
        }

        for (int i = 0; i < fieldCount; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
            free(fields[i]);
        }
        printf("\n");
    }

    fclose(file);
}

// Function to display usage information
void displayUsage(const char *programName) {
    printf("Usage: %s <filename>\n", programName);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage(argv[0]);
        return EXIT_FAILURE;
    }

    readCSV(argv[1]);

    return EXIT_SUCCESS;
}