//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

void printRetroHeader() {
    printf("***********************************\n");
    printf("        RETRO CSV READER          \n");
    printf("***********************************\n");
    printf("  Welcome to the Vintage Data Vault!\n");
    printf("***********************************\n\n");
}

void parseCSVLine(char *line, char fields[MAX_FIELDS][MAX_LINE_LENGTH], int *field_count) {
    char *token;
    *field_count = 0;

    token = strtok(line, ",");
    while (token != NULL && *field_count < MAX_FIELDS) {
        strcpy(fields[*field_count], token);
        (*field_count)++;
        token = strtok(NULL, ",");
    }
}

void printParsedCSV(int row, char fields[MAX_FIELDS][MAX_LINE_LENGTH], int field_count) {
    printf("Row %d: \n", row);
    for (int i = 0; i < field_count; i++) {
        printf("  Field %d: %s\n", i + 1, fields[i]);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char fields[MAX_FIELDS][MAX_LINE_LENGTH];
    int field_count;

    printRetroHeader();

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    int row = 1;
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character
        line[strcspn(line, "\n")] = 0;
        
        parseCSVLine(line, fields, &field_count);
        printParsedCSV(row, fields, field_count);
        row++;
    }

    fclose(file);
    printf("***********************************\n");
    printf("       Happy Data Exploring!      \n");
    printf("***********************************\n");

    return 0;
}