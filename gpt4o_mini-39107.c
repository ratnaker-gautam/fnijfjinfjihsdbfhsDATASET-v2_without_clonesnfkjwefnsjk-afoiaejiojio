//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
} Word;

int load_dictionary(const char *filename, Word *dictionary, int max_words) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open dictionary file.\n");
        return 0;
    }

    int count = 0;
    while (count < max_words && fscanf(file, "%99s", dictionary[count].word) == 1) {
        count++;
    }
    
    fclose(file);
    return count;
}

int is_word_in_dictionary(const char *word, Word *dictionary, int dictionary_size) {
    for (int i = 0; i < dictionary_size; i++) {
        if (strcasecmp(word, dictionary[i].word) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void spell_check(const char *filename, Word *dictionary, int dictionary_size) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open text file for spell checking.\n");
        return;
    }

    char buffer[MAX_WORD_LENGTH];
    printf("Misspelled words:\n");
    
    while (fscanf(file, "%99s", buffer) == 1) {
        // Remove punctuation
        char *p = buffer + strlen(buffer) - 1;
        while (p >= buffer && !isalnum((unsigned char)*p)) {
            *p-- = '\0';
        }
        if (!is_word_in_dictionary(buffer, dictionary, dictionary_size)) {
            printf("%s\n", buffer);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <dictionary_file> <text_file>\n", argv[0]);
        return 1;
    }

    Word dictionary[MAX_WORDS];
    int dictionary_size = load_dictionary(argv[1], dictionary, MAX_WORDS);
    
    if (dictionary_size == 0) {
        return 1;
    }

    spell_check(argv[2], dictionary, dictionary_size);

    return 0;
}