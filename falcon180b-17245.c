//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

int is_spam(char *message);

int main() {
    char message[1000];
    printf("Enter a message: ");
    fgets(message, 1000, stdin);
    if (is_spam(message)) {
        printf("Spam detected!\n");
    } else {
        printf("Message is safe.\n");
    }
    return 0;
}

int is_spam(char *message) {
    char *words[MAX_WORDS];
    int num_words = 0;
    char word[MAX_WORD_LENGTH];
    int i, j;
    int spam_count = 0;

    // Split message into words
    char *token = strtok(message, " ");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            break;
        }
        strcpy(word, token);
        words[num_words++] = word;
        token = strtok(NULL, " ");
    }

    // Check each word for spammy content
    for (i = 0; i < num_words; i++) {
        for (j = 0; j < strlen(words[i]); j++) {
            if (isupper(words[i][j])) {
                spam_count++;
            }
        }
    }

    if (spam_count >= 3) {
        return 1;
    } else {
        return 0;
    }
}