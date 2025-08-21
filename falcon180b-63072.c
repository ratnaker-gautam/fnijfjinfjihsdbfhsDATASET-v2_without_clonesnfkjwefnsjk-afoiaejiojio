//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

int spam_detection(char *email, int *is_spam);

int main() {
    char email[1000];
    int is_spam;

    printf("Enter an email:\n");
    fgets(email, MAX_WORDS, stdin);

    is_spam = 0;
    spam_detection(email, &is_spam);

    if (is_spam) {
        printf("Email is spam.\n");
    } else {
        printf("Email is not spam.\n");
    }

    return 0;
}

int spam_detection(char *email, int *is_spam) {
    char *words[MAX_WORDS];
    int num_words = 0;
    int word_lengths[MAX_WORD_LENGTH];
    int i;

    char *token = strtok(email, " ");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            break;
        }
        words[num_words] = token;
        word_lengths[num_words] = strlen(token);
        num_words++;
        token = strtok(NULL, " ");
    }

    if (num_words == 0) {
        *is_spam = 1;
        return 0;
    }

    for (i = 0; i < num_words; i++) {
        if (word_lengths[i] > 5 && words[i][0] == 'v' && words[i][1] == 'i' && words[i][2] == 'a' && words[i][3] == 'g' && words[i][4] == 'r' && words[i][5] == 'a') {
            *is_spam = 1;
            return 0;
        }
    }

    *is_spam = 0;
    return 0;
}