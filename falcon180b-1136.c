//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_t {
    char word[MAX_WORD_LENGTH];
    int is_spam;
};

int is_spam(char *word) {
    if (strcasecmp(word, "viagra") == 0) {
        return 1;
    } else if (strcasecmp(word, "cialis") == 0) {
        return 1;
    } else if (strcasecmp(word, "free") == 0) {
        return 1;
    } else if (strcasecmp(word, "money") == 0) {
        return 1;
    } else if (strcasecmp(word, "earn") == 0) {
        return 1;
    } else if (strcasecmp(word, "work") == 0) {
        return 1;
    } else if (strcasecmp(word, "from") == 0) {
        return 1;
    } else if (strcasecmp(word, "home") == 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    struct word_t words[MAX_WORDS];
    int num_words = 0;
    int is_spam_message = 0;

    printf("Enter message to check for spam: ");
    fgets(input, MAX_WORD_LENGTH, stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            break;
        }

        strcpy(words[num_words].word, token);
        words[num_words].is_spam = is_spam(token);
        num_words++;

        token = strtok(NULL, " ");
    }

    for (int i = 0; i < num_words; i++) {
        if (words[i].is_spam) {
            is_spam_message = 1;
            break;
        }
    }

    if (is_spam_message) {
        printf("Message is spam\n");
    } else {
        printf("Message is not spam\n");
    }

    return 0;
}