//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MIN_WORD_LEN 3

typedef struct {
    char word[MAX_WORDS];
    int count;
} WordCount;

void add_word(char *word, WordCount *word_counts, int count) {
    int i = 0;
    while (i < MAX_WORDS && word_counts[i].word[0]!= '\0') {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count += count;
            return;
        }
        i++;
    }
    strcpy(word_counts[i].word, word);
    word_counts[i].count = count;
}

int is_spam(char *text, WordCount *word_counts) {
    int spam_score = 0;
    int i = 0;
    char *word;
    while ((word = strtok(text, " "))!= NULL) {
        i++;
        if (i > MAX_WORDS) break;
        word[strcspn(word, "\n")] = '\0';
        if (strlen(word) < MIN_WORD_LEN) continue;
        add_word(word, word_counts, 1);
        if (word_counts[i].count > 1) {
            spam_score += word_counts[i].count;
        }
    }
    if (spam_score > 0) {
        return 1;
    }
    return 0;
}

int main() {
    char text[] = "Buy now and save big on our amazing products! Limited time offer! Don't miss out!";
    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));
    if (is_spam(text, word_counts)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }
    return 0;
}