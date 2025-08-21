//MISTRAL-7B DATASET v1.0 Category: Compression algorithms ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CHAR 256
#define BUFFER_SIZE 1024

typedef struct {
    int count[MAX_CHAR];
    char str[MAX_CHAR];
} FrequencyTable;

void initializeFrequencyTable(FrequencyTable *table) {
    int i;
    for (i = 0; i < MAX_CHAR; i++) {
        table->count[i] = 0;
    }
}

int getNextChar(FILE *inputFile, char *buffer, int *index) {
    int c = fgetc(inputFile);
    if (c != EOF) {
        buffer[*index] = (char)c;
        (*index)++;
    }
    return c;
}

void buildFrequencyTable(FILE *inputFile, FrequencyTable *table, char *buffer, int *index) {
    int c;
    while ((c = getNextChar(inputFile, buffer, index)) != EOF) {
        table->count[c]++;
    }
}

void generateCompressedString(FrequencyTable table, char *output) {
    int i;
    int length = 0;
    for (i = 0; i < MAX_CHAR; i++) {
        if (table.count[i] > 0) {
            output[length++] = i;
            output[length++] = ':';
            output[length++] = (char)(table.count[i] / 26 + 'A');
            output[length++] = table.str[i];
        }
    }
    output[length] = '\0';
}

int main(int argc, char *argv[]) {
    FILE *inputFile;
    FrequencyTable table;
    char buffer[BUFFER_SIZE];
    int index = 0;

    if (argc != 3) {
        printf("Usage: %s <inputFile> <outputFile>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "rb");
    if (inputFile == NULL) {
        perror("Error opening input file.\n");
        return 1;
    }

    initializeFrequencyTable(&table);
    buildFrequencyTable(inputFile, &table, buffer, &index);

    fclose(inputFile);

    char output[BUFFER_SIZE];
    generateCompressedString(table, output);

    inputFile = fopen(argv[2], "wb");
    if (inputFile == NULL) {
        perror("Error opening output file.\n");
        return 1;
    }

    fwrite(&table.count, sizeof(int), MAX_CHAR, inputFile);
    fwrite(output, sizeof(char), strlen(output), inputFile);

    fclose(inputFile);

    printf("Compression completed successfully.\n");

    return 0;
}