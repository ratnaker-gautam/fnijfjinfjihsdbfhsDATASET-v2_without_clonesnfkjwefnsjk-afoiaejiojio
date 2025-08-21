//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int length;
    int score;
} word_t;

int compare_scores(const void *a, const void *b) {
    const word_t *w1 = a;
    const word_t *w2 = b;
    return w2->score - w1->score;
}

int main() {
    char input_string[100];
    printf("Enter a string: ");
    fgets(input_string, 100, stdin);
    int num_words = 0;
    word_t words[MAX_WORDS];
    char *token = strtok(input_string, " ");
    while (token!= NULL && num_words < MAX_WORDS) {
        if (strlen(token) > 0) {
            word_t new_word;
            new_word.word = token;
            new_word.length = strlen(token);
            new_word.score = 0;
            int i;
            for (i = 0; i < new_word.length; i++) {
                if (isalpha(new_word.word[i])) {
                    new_word.score += (int)pow(i + 1, new_word.length);
                }
            }
            qsort(words, num_words, sizeof(word_t), compare_scores);
            int j;
            for (j = 0; j < num_words; j++) {
                if (words[j].score <= new_word.score) {
                    break;
                }
            }
            memmove(words + j + 1, words + j, sizeof(word_t) * (num_words - j));
            words[j] = new_word;
            num_words++;
        }
        token = strtok(NULL, " ");
    }
    printf("Sorted words by score:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i].word, words[i].score);
    }
    return 0;
}