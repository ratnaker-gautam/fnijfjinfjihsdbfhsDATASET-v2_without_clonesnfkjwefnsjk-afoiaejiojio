//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char *english;
    char *alien;
} translation_t;

translation_t translations[MAX_WORDS];
int num_translations = 0;

void init_translations() {
    translations[num_translations++] = (translation_t) {"hello", "zibbly"};
    translations[num_translations++] = (translation_t) {"world", "floop"};
}

int main() {
    init_translations();

    char input[MAX_WORD_LENGTH];
    bool is_first_word = true;

    printf("Enter text to translate:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_translations; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].alien);
                break;
            }
        }

        if (i == num_translations) {
            if (is_first_word) {
                printf("unknown word: %s", token);
                is_first_word = false;
            }
        }

        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}