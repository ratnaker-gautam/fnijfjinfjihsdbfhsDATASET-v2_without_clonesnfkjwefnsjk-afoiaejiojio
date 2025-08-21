//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: ephemeral
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void init_dictionary(Word dictionary[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        dictionary[i].count = 0;
        strcpy(dictionary[i].word, "");
    }
}

int is_word(char str[WORD_LENGTH], Word dictionary[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcasecmp(dictionary[i].word, str) == 0) {
            dictionary[i].count++;
            return 1;
        }
    }

    Word new_word = {strdup(str), 1};
    for (int i = 0; i < MAX_WORDS; i++) {
        if (i == MAX_WORDS - 1) {
            Word *new_array = realloc(dictionary, sizeof(Word) * (MAX_WORDS + 1));
            if (!new_array) {
                free(new_word.word);
                return 0;
            }
            dictionary = new_array;
        }
        if (strcmp(dictionary[i].word, "") == 0) {
            strcpy(dictionary[i].word, strdup(str));
            dictionary[i].count = 1;
            return 1;
        }
    }

    Word *new_array = realloc(dictionary, sizeof(Word) * (MAX_WORDS + 1));
    if (!new_array) {
        free(new_word.word);
        return 0;
    }
    dictionary = new_array;

    strcpy(dictionary[MAX_WORDS - 1].word, strdup(str));
    dictionary[MAX_WORDS - 1].count = 1;
    return 1;
}

int is_spam(char *text, Word dictionary[MAX_WORDS]) {
    char words[10][WORD_LENGTH];
    int num_words = 0;
    char *token;

    for (char *text_ptr = strtok(text, " .,\\n:;!"); text_ptr; text_ptr = strtok(NULL, " .,\\n:;!")) {
        if (num_words >= 10) {
            break;
        }
        strcpy(words[num_words++], text_ptr);
    }

    int spam_score = 0;

    for (int i = 0; i < num_words; i++) {
        if (is_word(words[i], dictionary)) {
            spam_score += dictionary[i].count;
        }
    }

    return spam_score > 5;
}

int main() {
    srand(time(NULL));
    Word dictionary[MAX_WORDS];
    init_dictionary(dictionary);

    char text[1000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    if (is_spam(text, dictionary)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}