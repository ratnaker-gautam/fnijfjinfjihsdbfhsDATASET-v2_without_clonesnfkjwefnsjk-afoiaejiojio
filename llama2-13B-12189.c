//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WORD_COUNT_MAX 10000

struct word {
    char *word;
    int count;
};

int main() {
    srand(time(NULL));

    // Generate a random text
    char text[100];
    for (int i = 0; i < 100; i++) {
        text[i] = 'a' + (rand() % 26);
    }

    // Tokenize the text into words
    char *words[WORD_COUNT_MAX];
    int words_count = 0;
    char *p = text;
    while (p != NULL && words_count < WORD_COUNT_MAX) {
        char *q = strchr(p, ' ');
        if (q != NULL) {
            *q = '\0';
            words[words_count++] = p;
            p = q + 1;
        } else {
            words[words_count++] = p;
            p = NULL;
        }
    }

    // Count the words
    struct word *word_counts = calloc(words_count, sizeof(struct word));
    for (int i = 0; i < words_count; i++) {
        word_counts[i].word = words[i];
        word_counts[i].count = 1;
    }

    // Update the word counts
    for (int i = 0; i < words_count; i++) {
        for (int j = i + 1; j < words_count; j++) {
            if (strcmp(word_counts[i].word, word_counts[j].word) == 0) {
                word_counts[i].count++;
            }
        }
    }

    // Print the word counts
    for (int i = 0; i < words_count; i++) {
        printf("%d. %s (%d times)\n", i + 1, word_counts[i].word, word_counts[i].count);
    }

    return 0;
}