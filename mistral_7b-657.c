//MISTRAL-7B DATASET v1.0 Category: Data mining ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define HASH_SIZE 10001

typedef struct Word {
    char str[MAX_WORD_LENGTH + 1];
    int count;
} Word;

int hash(char *str) {
    int h = 5381;
    int length = strlen(str);

    for (int i = 0; i < length; ++i)
        h = ((h << 5) + h) + str[i];

    return h % HASH_SIZE;
}

void load_file(char *filename, Word table[HASH_SIZE]) {
    FILE *file = fopen(filename, "r");
    char line[1024], word[MAX_WORD_LENGTH + 1];
    int hash_val;

    if (!file) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n.,;:!?()[]{}");
        while (token) {
            strcpy(word, token);
            for (int i = 0; word[i]; ++i)
                if (isalpha(word[i]))
                    word[i] = tolower(word[i]);

            hash_val = hash(word);
            if (table[hash_val].count) {
                strcpy(table[hash_val].str, strcat(table[hash_val].str, " "));
                strcat(table[hash_val].str, word);
            } else {
                strcpy(table[hash_val].str, word);
                table[hash_val].count = 1;
            }

            token = strtok(NULL, " \t\n.,;:!?()[]{}");
        }
    }

    fclose(file);
}

void print_table(Word table[HASH_SIZE]) {
    int max_count = 0;
    Word *max_word = NULL;

    for (int i = 0; i < HASH_SIZE; ++i) {
        if (table[i].count > max_count) {
            max_count = table[i].count;
            max_word = &table[i];
        }
    }

    printf("Most frequent word: '%s' with %d occurrences\n", max_word->str, max_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Word table[HASH_SIZE];
    load_file(argv[1], table);
    print_table(table);

    return 0;
}