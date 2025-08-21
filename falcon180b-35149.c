//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define WORD_LEN 10

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

void add_word(WordCount *word_counts, char *word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }
    strcpy(word_counts[MAX_WORDS - 1].word, word);
    word_counts[MAX_WORDS - 1].count = 1;
}

int is_spam(char *message) {
    int i, j;
    char word[WORD_LEN];
    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            j = 0;
            while (isalpha(message[i + j])) {
                j++;
            }
            strncpy(word, &message[i], j);
            word[j] = '\0';
            add_word(word_counts, word);
        }
    }

    int total_words = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, "")!= 0) {
            total_words++;
        }
    }

    int spam_words = 0;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 1) {
            spam_words++;
        }
    }

    return ((float)spam_words / total_words) > 0.1;
}

int main() {
    char message[1000];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    if (is_spam(message)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}