//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_COUNT 100

struct noble_word {
    char *word;
    int count;
};

void knightly_word_count(char *phrase) {
    int i, j;
    struct noble_word *words;

    words = (struct noble_word *)calloc(MAX_WORD_COUNT, sizeof(struct noble_word));

    for (i = 0; i < strlen(phrase); i++) {
        if (isalpha(phrase[i])) {
            j = 0;
            while (j < MAX_WORD_COUNT && isalpha(words[j].word[0])) {
                if (strcmp(words[j].word, phrase + i) == 0) {
                    words[j].count++;
                    break;
                }
                j++;
            }
            if (j == MAX_WORD_COUNT) {
                words[j].word = (char *)calloc(1, sizeof(char));
                words[j].count = 1;
                strcpy(words[j].word, phrase + i);
            }
        }
    }

    for (i = 0; i < MAX_WORD_COUNT; i++) {
        if (words[i].count > 0) {
            printf("The %s word appears %d times in the phrase.\n", words[i].word, words[i].count);
        }
    }

    free(words);
}

int main() {
    char phrase[] = "The quick brown fox jumps over the lazy dog";

    knightly_word_count(phrase);

    return 0;
}