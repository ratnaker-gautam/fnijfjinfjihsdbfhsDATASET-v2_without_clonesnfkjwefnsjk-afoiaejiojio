//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define DICTIONARY_FILE "dictionary.txt"
#define MAX_DICTIONARY_SIZE 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} dictionary_entry_t;

dictionary_entry_t dictionary[MAX_DICTIONARY_SIZE];
int dictionary_size = 0;

void load_dictionary(void) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (!file) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH + 1];
    while (fgets(line, sizeof(line), file)) {
        int len = strlen(line);
        if (len == MAX_WORD_LENGTH) {
            printf("Error: dictionary word too long.\n");
            exit(1);
        }
        line[len] = '\0';

        dictionary_entry_t entry = {.word = line,.count = 0};
        if (dictionary_size >= MAX_DICTIONARY_SIZE) {
            printf("Error: dictionary is full.\n");
            exit(1);
        }
        dictionary[dictionary_size++] = entry;
    }

    fclose(file);
}

void print_suggestions(const char *word) {
    int max_suggestions = 5;
    int num_suggestions = 0;

    for (int i = 0; i < dictionary_size; i++) {
        int j = 0;
        while (j < strlen(dictionary[i].word) && tolower(dictionary[i].word[j]) == tolower(word[j])) {
            j++;
        }
        if (j == strlen(dictionary[i].word)) {
            printf("%s\n", dictionary[i].word);
            num_suggestions++;
            if (num_suggestions >= max_suggestions) {
                break;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    load_dictionary();

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Error: could not open text file.\n");
        return 1;
    }

    char word[MAX_WORD_LENGTH + 1];
    int word_len = 0;
    while (fscanf(file, "%s", word)!= EOF) {
        int len = strlen(word);
        if (len == MAX_WORD_LENGTH) {
            printf("Error: text word too long.\n");
            fclose(file);
            return 1;
        }
        word_len += len;

        char *ptr = word;
        while (*ptr) {
            if (!isalpha(*ptr)) {
                *ptr = '\0';
            }
            ptr++;
        }

        int is_misspelled = 1;
        for (int i = 0; i < dictionary_size; i++) {
            if (strcmp(dictionary[i].word, word) == 0) {
                dictionary[i].count++;
                is_misspelled = 0;
                break;
            }
        }

        if (is_misspelled) {
            printf("Misspelled word: %s\n", word);
            print_suggestions(word);
        }
    }

    fclose(file);
    return 0;
}