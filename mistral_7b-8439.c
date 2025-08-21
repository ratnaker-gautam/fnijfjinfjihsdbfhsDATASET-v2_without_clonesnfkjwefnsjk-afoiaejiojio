//MISTRAL-7B DATASET v1.0 Category: Spell checking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define DICTIONARY_FILE "dictionary.txt"

typedef struct {
    char word[WORD_LENGTH];
    int is_valid;
} Word;

void load_dictionary(Word dictionary[MAX_WORDS]) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Error: Unable to open dictionary file!\n");
        exit(1);
    }

    int word_index = 0;
    char word_buffer[WORD_LENGTH];

    while (fgets(word_buffer, sizeof(word_buffer), file)) {
        size_t len = strlen(word_buffer);
        if (len > WORD_LENGTH - 1) {
            printf("Warning: Word '%s' is too long!\n", word_buffer);
            continue;
        }

        strcpy(dictionary[word_index].word, word_buffer);
        dictionary[word_index].is_valid = 1;
        word_index++;
    }

    fclose(file);
}

int is_valid_word(Word dictionary[MAX_WORDS], char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(dictionary[i].word, word) == 0) {
            return dictionary[i].is_valid;
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    Word dictionary[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s <word>\n", argv[0]);
        return 1;
    }

    load_dictionary(dictionary);

    char user_word[WORD_LENGTH];
    strcpy(user_word, argv[1]);

    int is_valid = is_valid_word(dictionary, user_word);

    if (is_valid) {
        printf("Congratulations! '%s' is a valid word!\n", user_word);
    } else {
        printf("Uh-oh! '%s' is not a valid word. Maybe you meant to spell it differently?\n", user_word);
    }

    return 0;
}