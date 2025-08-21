//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
};

int main() {
    char input[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    int num_words = 0;
    char output[MAX_WORD_LENGTH];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter English words separated by spaces:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    // Split input string into individual words
    char *word = strtok(input, " ");
    while (word!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words entered.\n");
            exit(1);
        }
        strcpy(words[num_words].english, word);
        strcpy(words[num_words].alien, "");
        num_words++;
        word = strtok(NULL, " ");
    }

    // Translate words to alien language
    for (int i = 0; i < num_words; i++) {
        printf("Translating '%s'...\n", words[i].english);
        for (int j = 0; j < MAX_WORD_LENGTH; j++) {
            if (words[i].english[j] == '\0') {
                break;
            }
            if (words[i].english[j] == 'a' || words[i].english[j] == 'e' || words[i].english[j] == 'i' || words[i].english[j] == 'o' || words[i].english[j] == 'u') {
                words[i].alien[j] = 'z';
            } else {
                words[i].alien[j] = words[i].english[j] + 13;
            }
        }
        words[i].alien[MAX_WORD_LENGTH - 1] = '\0';
    }

    // Print translations
    printf("\nAlien translations:\n");
    for (int i = 0; i < num_words; i++) {
        printf("'%s' -> '%s'\n", words[i].english, words[i].alien);
    }

    return 0;
}