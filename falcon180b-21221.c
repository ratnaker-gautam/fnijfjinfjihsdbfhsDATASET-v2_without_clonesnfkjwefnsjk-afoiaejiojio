//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define SPAM_THRESHOLD 5

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int isSpam(char *email) {
    int totalWords = 0;
    int spamWords = 0;
    WordCount words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    char *token = strtok(email, " ");
    while (token!= NULL) {
        totalWords++;
        int i;
        for (i = 0; i < MAX_WORD_LENGTH && token[i]!= '\0'; i++) {
            if (!isalpha(token[i])) {
                token[i] = '\0';
            }
        }
        int j;
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(words[j].word, token) == 0) {
                words[j].count++;
                break;
            }
        }
        if (j == MAX_WORDS) {
            if (totalWords >= MAX_WORDS) {
                break;
            }
            strncpy(words[totalWords].word, token, MAX_WORD_LENGTH);
            words[totalWords].count = 1;
            totalWords++;
        }
        token = strtok(NULL, " ");
    }

    for (int i = 0; i < totalWords; i++) {
        if (words[i].count >= SPAM_THRESHOLD) {
            spamWords++;
        }
    }

    return (float)spamWords / totalWords >= 0.5;
}

int main() {
    char email[1000];
    printf("Enter an email: ");
    fgets(email, sizeof(email), stdin);
    email[strcspn(email, "\n")] = '\0';

    if (isSpam(email)) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }

    return 0;
}