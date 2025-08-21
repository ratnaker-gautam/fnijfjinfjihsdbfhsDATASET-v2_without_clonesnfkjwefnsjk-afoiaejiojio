//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 20
#define SPAM_THRESHOLD 5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_email(char *email) {
    char *token = strtok(email, ".\n");
    int word_count = 0;
    WordCount words[MAX_WORDS];

    while (token!= NULL && word_count < MAX_WORDS) {
        int length = strlen(token);

        if (length >= MIN_WORD_LENGTH && length <= MAX_WORD_LENGTH) {
            WordCount *wc = &words[word_count];

            strcpy(wc->word, token);
            wc->count++;

            word_count++;
        }

        token = strtok(NULL, ".\n");
    }

    for (int i = 0; i < word_count; i++) {
        WordCount wc = words[i];

        if (wc.count >= SPAM_THRESHOLD) {
            printf("%s (%d)\n", wc.word, wc.count);
        }
    }
}

int main() {
    char email[10000];

    printf("Enter an email: ");
    fgets(email, sizeof(email), stdin);

    process_email(email);

    return 0;
}