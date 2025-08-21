//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ALIEN_LANGUAGE_WORDS 10
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int translation;
} AlienWord;

int main() {
    AlienWord words[ALIEN_LANGUAGE_WORDS];
    int i, j, numWords;
    char input[MAX_WORD_LEN];
    srand(time(NULL));

    // Initialize alien words
    for (i = 0; i < ALIEN_LANGUAGE_WORDS; i++) {
        words[i].word[0] = 'a' + rand() % 26;
        for (j = 1; j < MAX_WORD_LEN; j++) {
            words[i].word[j] = 'a' + rand() % 26;
        }
        words[i].translation = rand() % 100;
    }

    // Get number of words to translate from user
    printf("Enter the number of words you want to translate: ");
    scanf("%d", &numWords);

    // Translate words
    printf("Enter a word to translate: ");
    scanf("%s", input);
    for (i = 0; i < numWords; i++) {
        int found = 0;
        for (j = 0; j < ALIEN_LANGUAGE_WORDS; j++) {
            if (strcmp(words[j].word, input) == 0) {
                printf("%s translates to %d\n", input, words[j].translation);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s is not in the alien language.\n", input);
        }
    }

    return 0;
}