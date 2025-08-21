//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_NUM_WORDS 1000
#define SPAM_THRESHOLD 0.8

char *words[MAX_NUM_WORDS];
int num_words = 0;

void add_word(char *word) {
    if (num_words >= MAX_NUM_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    words[num_words++] = word;
}

int is_spam(char *message) {
    int i, j;
    int num_spam_words = 0;
    double spam_percentage = 0.0;

    // Count the number of spam words in the message
    for (i = 0; i < num_words; i++) {
        for (j = 0; j < strlen(message); j++) {
            if (tolower(message[j]) == tolower(words[i][0]) &&
                strncmp(message + j, words[i], strlen(words[i])) == 0) {
                num_spam_words++;
                break;
            }
        }
    }

    // Calculate the percentage of spam words
    spam_percentage = (double)num_spam_words / strlen(message) * 100.0;

    return spam_percentage >= SPAM_THRESHOLD;
}

int main() {
    char message[1000];
    int is_spam_result;

    printf("Enter a message to check for spam:\n");
    fgets(message, sizeof(message), stdin);

    // Remove newline character from message
    message[strcspn(message, "\n")] = '\0';

    // Add words to spam list
    add_word("viagra");
    add_word("cialis");
    add_word("levitra");
    add_word("pharmacy");
    add_word("enlargement");
    add_word("medication");
    add_word("prescription");
    add_word("discount");
    add_word("online");
    add_word("cheap");

    // Check if message is spam
    is_spam_result = is_spam(message);

    if (is_spam_result) {
        printf("Message is spam.\n");
    } else {
        printf("Message is not spam.\n");
    }

    return 0;
}