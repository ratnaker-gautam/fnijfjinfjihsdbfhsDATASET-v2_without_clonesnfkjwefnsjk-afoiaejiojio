//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_HASH_SIZE 10000
#define MAX_LINE_LENGTH 256
#define MAX_WORDS_PER_LINE 10

typedef struct {
    char symbol[3];
    char word[MAX_WORDS_PER_LINE][MAX_LINE_LENGTH];
    int num_words;
} HashEntry;

HashEntry *hash_table[MAX_HASH_SIZE];

unsigned int hash_func(const char *symbol) {
    unsigned int hash = 0;
    for (int i = 0; i < 3; ++i) {
        hash += tolower(symbol[i]) * (i + 1);
    }
    return hash % MAX_HASH_SIZE;
}

bool load_alienglyphs_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return false;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)) {
        char symbol[3];
        sscanf(line, "%2s%*s:", symbol);
        unsigned int hash = hash_func(symbol);

        HashEntry *entry = calloc(1, sizeof(HashEntry));
        strcpy(entry->symbol, symbol);

        int num_words = 0;
        char *token = strtok(line, " ");
        while (token && num_words < MAX_WORDS_PER_LINE) {
            strcpy(entry->word[num_words], token);
            ++num_words;
            token = strtok(NULL, " ");
        }

        entry->num_words = num_words;
        hash_table[hash] = entry;
    }

    fclose(file);
    return true;
}

void translate_sentence(const char *sentence) {
    unsigned int hash = hash_func(sentence);
    HashEntry *entry = hash_table[hash];

    if (!entry) {
        printf("Unknown Alien Language sentence.\n");
        return;
    }

    char *symbol_start = sentence;
    while (*sentence && (strlen(sentence) < MAX_LINE_LENGTH - 3)) {
        int len = 0;
        while (strlen(sentence) > len + 2 && isalpha(sentence[len]) && isalpha(sentence[len + 1])) {
            ++len;
        }
        if (len < 2) {
            break;
        }
        char symbol[3];
        strncpy(symbol, sentence, len + 1);
        symbol[len + 1] = '\0';

        unsigned int entry_hash = hash_func(symbol);
        HashEntry *entry2 = hash_table[entry_hash];

        if (!entry2 || strcmp(entry->symbol, entry2->symbol)) {
            printf("Invalid Alien Language symbols: %s\n", symbol);
            return;
        }

        int i;
        for (i = 0; i < entry->num_words; ++i) {
            if (strcmp(entry2->word[i], "?") != 0) {
                printf("%s ", entry->word[i]);
            }
        }

        sentence += len + 1;
    }

    printf("\n");
}

int main() {
    const char *filename1 = "glyphs1.txt";
    const char *filename2 = "glyphs2.txt";

    if (!load_alienglyphs_file(filename1)) {
        return 1;
    }

    if (!load_alienglyphs_file(filename2)) {
        return 1;
    }

    char sentence[MAX_LINE_LENGTH];
    while (fgets(sentence, MAX_LINE_LENGTH, stdin)) {
        translate_sentence(sentence);
    }

    return 0;
}