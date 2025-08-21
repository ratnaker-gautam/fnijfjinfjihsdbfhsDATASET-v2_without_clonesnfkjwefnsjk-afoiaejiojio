//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: genius
// Spam Detection System

#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100
#define WORD_LENGTH 5
#define SPAM_THRESHOLD 3

int count_words(char *message) {
    int count = 0;
    char *ptr = message;
    while (*ptr != '\0') {
        if (*ptr == ' ' || *ptr == '\t') {
            count++;
        }
        ptr++;
    }
    return count;
}

int count_spam_words(char *message) {
    int count = 0;
    char *ptr = message;
    while (*ptr != '\0') {
        if (*ptr == 's' || *ptr == 'p' || *ptr == 'a' || *ptr == 'm') {
            count++;
        }
        ptr++;
    }
    return count;
}

int main() {
    char message[MAX_LENGTH];
    int num_words, num_spam_words;

    printf("Enter a message: ");
    fgets(message, MAX_LENGTH, stdin);

    num_words = count_words(message);
    num_spam_words = count_spam_words(message);

    if (num_words < WORD_LENGTH || num_spam_words > SPAM_THRESHOLD) {
        printf("Message is SPAM\n");
    } else {
        printf("Message is HAM\n");
    }

    return 0;
}