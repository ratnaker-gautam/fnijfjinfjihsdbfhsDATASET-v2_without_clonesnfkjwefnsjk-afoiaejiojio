//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"
#define TEXT_FILE "input.txt"

int load_dictionary(const char *filename, char words[][MAX_WORD_LENGTH], int max_words);
int check_word(const char *word, char words[][MAX_WORD_LENGTH], int word_count);
void to_lowercase(char *str);
void strip_newline(char *str);

int main() {
    char dictionary[10000][MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count;

    word_count = load_dictionary(DICTIONARY_FILE, dictionary, 10000);

    if (word_count == -1) {
        fprintf(stderr, "Failed to load dictionary.\n");
        return 1;
    }

    FILE *file = fopen(TEXT_FILE, "r");
    if (file == NULL) {
        fprintf(stderr, "Failed to open %s.\n", TEXT_FILE);
        return 1;
    }

    printf("Checking spelling in %s:\n", TEXT_FILE);
    while (fscanf(file, "%s", word) == 1) {
        to_lowercase(word);
        strip_newline(word);
        if (check_word(word, dictionary, word_count) == 0) {
            printf("Misspelled: %s\n", word);
        }
    }

    fclose(file);
    return 0;
}

int load_dictionary(const char *filename, char words[][MAX_WORD_LENGTH], int max_words) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    int count = 0;
    while (fgets(words[count], MAX_WORD_LENGTH, file) != NULL && count < max_words) {
        strip_newline(words[count]);
        count++;
    }

    fclose(file);
    return count;
}

int check_word(const char *word, char words[][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(word, words[i]) == 0) {
            return 1; // Found in dictionary
        }
    }
    return 0; // Not found
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void strip_newline(char *str) {
    char *pos;
    if ((pos = strchr(str, '\n')) != NULL) {
        *pos = '\0';
    }
}