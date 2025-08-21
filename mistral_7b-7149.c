//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define TABLE_SIZE 10000

typedef struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int hashFunction(char *str) {
    int hash = 5381;
    int c;

    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    }

    return hash % TABLE_SIZE;
}

int main(int argc, char *argv[]) {
    FILE *inputFile = NULL;
    FILE *outputFile = NULL;
    Word table[TABLE_SIZE];

    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (!inputFile) {
        perror("Error opening input file.");
        return 1;
    }

    outputFile = fopen(argv[2], "w");
    if (!outputFile) {
        perror("Error opening output file.");
        fclose(inputFile);
        return 1;
    }

    for (int i = 0; i < TABLE_SIZE; i++) {
        table[i].count = 0;
    }

    char word[MAX_WORD_LENGTH];
    int index;

    while (fscanf(inputFile, "%s%*c", word) != EOF) {
        toLowerCase(word);
        index = hashFunction(word);
        table[index].count++;
    }

    fclose(inputFile);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0) {
            fprintf(outputFile, "%s: %d\n", table[i].word, table[i].count);
        }
    }

    fclose(outputFile);

    printf("Word frequency table generated successfully!\n");

    return 0;
}