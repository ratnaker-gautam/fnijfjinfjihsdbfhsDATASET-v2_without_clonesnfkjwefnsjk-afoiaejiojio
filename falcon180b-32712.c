//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

// Define the alien language
char alien_alphabet[] = "abcdefghijklmnopqrstuvwxyz";

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} WordTranslation;

void generate_random_string(char* str, int length) {
    for (int i = 0; i < length; i++) {
        str[i] = alien_alphabet[(int)(rand() % strlen(alien_alphabet))];
    }
    str[length] = '\0';
}

int main() {
    srand(time(NULL));

    // Initialize the dictionary
    WordTranslation dictionary[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        generate_random_string(dictionary[i].word, rand() % MAX_WORD_LENGTH + 1);
        generate_random_string(dictionary[i].translation, rand() % MAX_WORD_LENGTH + 1);
    }

    // Translate a sentence
    char sentence[MAX_WORD_LENGTH * 10];
    printf("Enter a sentence to translate: ");
    fgets(sentence, sizeof(sentence), stdin);

    // Tokenize the sentence
    char* token = strtok(sentence, " ");
    while (token!= NULL) {
        // Look up the word in the dictionary
        bool found = false;
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(token, dictionary[i].word) == 0) {
                printf("%s -> %s\n", token, dictionary[i].translation);
                found = true;
                break;
            }
        }

        // If the word is not found, generate a random translation
        if (!found) {
            generate_random_string(dictionary[rand() % MAX_WORDS].translation, rand() % MAX_WORD_LENGTH + 1);
            printf("%s -> %s\n", token, dictionary[rand() % MAX_WORDS].translation);
        }

        token = strtok(NULL, " ");
    }

    return 0;
}