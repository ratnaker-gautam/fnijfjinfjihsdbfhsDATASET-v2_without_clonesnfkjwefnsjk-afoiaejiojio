//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 32
#define MAX_KEY_SIZE 64
#define MAX_VALUE_SIZE 256

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    char key[MAX_KEY_SIZE];
    char value[MAX_VALUE_SIZE];
    int word_count = 0;
    Metadata metadata[MAX_LINE_SIZE];
    int metadata_count = 0;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, input_file)!= NULL) {
        word_count = 0;
        strcpy(key, "");
        strcpy(value, "");

        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            if (word_count == 0) {
                strcpy(key, word);
            } else if (word_count == 1) {
                strcpy(value, word);
            }
            word_count++;
            token = strtok(NULL, " ");
        }

        if (strlen(key) > 0 && strlen(value) > 0) {
            strcpy(metadata[metadata_count].key, key);
            strcpy(metadata[metadata_count].value, value);
            metadata_count++;
        }
    }

    fclose(input_file);

    printf("Metadata:\n");
    for (int i = 0; i < metadata_count; i++) {
        printf("Key: %s\nValue: %s\n\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}