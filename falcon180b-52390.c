//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} Word;

void load_dictionary(Word *dictionary) {
    // Load dictionary words from a file or hard-coded list
    //...
}

void spell_check(char *text, Word *dictionary) {
    char word[MAX_WORD_LENGTH];
    int word_length = 0;
    bool in_word = false;
    bool last_char_alpha = false;

    for (int i = 0; i < strlen(text); i++) {
        char c = tolower(text[i]);

        if (isalpha(c)) {
            last_char_alpha = true;
        } else if (in_word) {
            in_word = false;
            word[word_length] = '\0';
            bool found = false;

            for (int j = 0; j < MAX_WORDS; j++) {
                if (strcmp(dictionary[j].word, word) == 0) {
                    dictionary[j].is_correct = true;
                    found = true;
                    break;
                }
            }

            if (!found) {
                printf("Possible spelling error: %s\n", word);
            }
        } else if (last_char_alpha) {
            in_word = true;
            word[word_length++] = c;
        }
    }

    if (in_word) {
        word[word_length] = '\0';
        bool found = false;

        for (int j = 0; j < MAX_WORDS; j++) {
            if (strcmp(dictionary[j].word, word) == 0) {
                dictionary[j].is_correct = true;
                found = true;
                break;
            }
        }

        if (!found) {
            printf("Possible spelling error: %s\n", word);
        }
    }
}

int main() {
    Word dictionary[MAX_WORDS];
    load_dictionary(dictionary);

    char text[1000];
    printf("Enter text to spell check: ");
    fgets(text, sizeof(text), stdin);

    spell_check(text, dictionary);

    return 0;
}