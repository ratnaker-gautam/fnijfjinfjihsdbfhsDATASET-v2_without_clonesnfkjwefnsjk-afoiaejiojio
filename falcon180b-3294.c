//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define SPAM_THRESHOLD 0.9

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct word_count word_counts[MAX_WORDS];
int num_words = 0;

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int is_spam(char *message) {
    int i, j, k;
    char *word;
    int spam_count = 0;

    for (i = 0; i < num_words; i++) {
        word_counts[i].count = 0;
    }

    word = strtok(message, " ");
    while (word!= NULL) {
        for (j = 0; j < num_words; j++) {
            if (strcmp(word, word_counts[j].word) == 0) {
                word_counts[j].count++;
                break;
            }
        }
        if (j == num_words) {
            if (num_words >= MAX_WORDS) {
                return 0;
            }
            strncpy(word_counts[num_words].word, word, MAX_WORD_LENGTH);
            num_words++;
        }
        word = strtok(NULL, " ");
    }

    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (i = 0; i < num_words; i++) {
        if (word_counts[i].count > SPAM_THRESHOLD * num_words) {
            spam_count++;
        }
    }

    return spam_count > 0;
}

int main() {
    char message[1000];

    printf("Enter a message: ");
    fgets(message, sizeof(message), stdin);

    if (is_spam(message)) {
        printf("SPAM\n");
    } else {
        printf("NOT SPAM\n");
    }

    return 0;
}