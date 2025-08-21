//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

WordFrequency word_frequencies[MAX_WORDS];
int num_words = 0;

void add_word(char* word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word_frequencies[i].word, word) == 0) {
            word_frequencies[i].frequency++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words\n");
        exit(1);
    }
    strcpy(word_frequencies[num_words].word, word);
    word_frequencies[num_words].frequency = 1;
    num_words++;
}

bool is_spam(char* message) {
    int num_spam_words = 0;
    char* word = strtok(message, " ");
    while (word!= NULL) {
        for (int i = 0; i < num_words; i++) {
            if (strcmp(word_frequencies[i].word, word) == 0) {
                if (word_frequencies[i].frequency >= 3) {
                    num_spam_words++;
                }
            }
        }
        word = strtok(NULL, " ");
    }
    return (float)num_spam_words / strlen(message) >= 0.2;
}

int main() {
    char message[1000];
    while (fgets(message, sizeof(message), stdin)!= NULL) {
        if (is_spam(message)) {
            printf("Spam detected\n");
        } else {
            printf("No spam detected\n");
        }
    }
    return 0;
}