//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ALIEN_DICTIONARY_SIZE 100
#define WORD_LENGTH_MAX 20

struct alien_word {
    char word[WORD_LENGTH_MAX];
    int meaning;
};

void generate_alien_dictionary(struct alien_word *dictionary) {
    int i;
    for (i = 0; i < ALIEN_DICTIONARY_SIZE; ++i) {
        sprintf(dictionary[i].word, "%.*s%c", WORD_LENGTH_MAX, "xplort", (i % 3) + 'A');
        dictionary[i].meaning = rand() % 100;
    }
}

int main() {
    srand(time(NULL));
    struct alien_word dictionary[ALIEN_DICTIONARY_SIZE];
    generate_alien_dictionary(dictionary);

    char sentence[100];
    printf("Enter a sentence to translate:\n");
    fgets(sentence, sizeof(sentence), stdin);
    sentence[strcspn(sentence, "\n")] = '\0';

    char *token = strtok(sentence, " ");
    int total_meaning = 0;

    while (token != NULL) {
        int i;
        int meaning = 0;
        for (i = 0; i < ALIEN_DICTIONARY_SIZE; ++i) {
            if (strstr(token, dictionary[i].word) != NULL) {
                meaning = dictionary[i].meaning;
                break;
            }
        }

        if (i < ALIEN_DICTIONARY_SIZE) {
            total_meaning += meaning;
        } else {
            printf("Unknown word: %s\n", token);
            return 1;
        }

        token = strtok(NULL, " ");
    }

    printf("The meaning of the sentence is: %d\n", total_meaning);

    return 0;
}