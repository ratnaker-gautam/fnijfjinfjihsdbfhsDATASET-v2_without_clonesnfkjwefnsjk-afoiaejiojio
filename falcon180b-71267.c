//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char *english;
    char *cat;
} word_pair;

word_pair words[MAX_WORDS] = {
    {"hello", "meow"},
    {"goodbye", "purr"},
    {"thank you", "meow meow"},
    {"please", "purr purr"},
    {"sorry", "meow meow meow"},
    {"love", "purr purr purr"},
    {"hate", "hiss hiss"},
    {"yes", "meow"},
    {"no", "hiss"},
    {"maybe", "meow meow hiss"}
};

int main() {
    char input[MAX_WORD_LEN];
    char *token;
    int i, j;

    printf("Enter a sentence in English:\n");
    fgets(input, MAX_WORD_LEN, stdin);

    // Tokenize input sentence
    token = strtok(input, " ");
    while (token!= NULL) {
        // Convert token to lowercase
        for (i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Look for word in dictionary
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(token, words[j].english) == 0) {
                // Word found, print Cat translation
                printf("%s ", words[j].cat);
                break;
            }
        }

        if (j == MAX_WORDS) {
            // Word not found, print unknown word indicator
            printf("meow? ");
        }

        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}