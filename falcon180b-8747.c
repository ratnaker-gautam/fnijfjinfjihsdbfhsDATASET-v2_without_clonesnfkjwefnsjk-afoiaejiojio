//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 30
#define MIN_WORD_LENGTH 3
#define MAX_SPAM_SCORE 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int is_spam(char *text) {
    int i, j, k, score = 0;
    Word words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    for (i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            j = i;
            while (isalpha(text[j])) {
                j++;
            }
            k = j - i;
            if (k >= MIN_WORD_LENGTH && k <= MAX_WORD_LENGTH) {
                strncpy(words[hash(text + i) % MAX_WORDS].word, text + i, k);
                words[hash(text + i) % MAX_WORDS].count++;
            }
        }
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            score += words[i].count;
        }
    }

    return score > MAX_SPAM_SCORE;
}

int hash(char *word) {
    int i, sum = 0;
    for (i = 0; i < strlen(word); i++) {
        sum += tolower(word[i]);
    }
    return sum % MAX_WORDS;
}

int main() {
    char text[1000];
    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    if (is_spam(text)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}