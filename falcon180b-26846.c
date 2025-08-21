//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define MAX_LINE_LEN 200
#define NUM_WORDS_IN_SPAM 10
#define NUM_WORDS_IN_NON_SPAM 20

char *spam_words[NUM_WORDS_IN_SPAM] = {"spam", "junk", "garbage", "trash", "rubbish", "junk mail", "scam", "phishing", "fraud", "hoax"};
char *non_spam_words[NUM_WORDS_IN_NON_SPAM] = {"important", "urgent", "action", "request", "response", "reply", "notification", "update", "confirmation", "invitation"};

int is_spam(char *line) {
    int num_spam_words = 0;
    int num_non_spam_words = 0;
    char *word;
    char *spam_word;
    char *non_spam_word;

    word = strtok(line, " ");
    while (word!= NULL) {
        spam_word = strtok(spam_words, " ");
        non_spam_word = strtok(non_spam_words, " ");

        while (spam_word!= NULL && strcasecmp(word, spam_word) == 0) {
            num_spam_words++;
            spam_word = strtok(NULL, " ");
        }

        while (non_spam_word!= NULL && strcasecmp(word, non_spam_word) == 0) {
            num_non_spam_words++;
            non_spam_word = strtok(NULL, " ");
        }

        word = strtok(NULL, " ");
    }

    if (num_spam_words >= NUM_WORDS_IN_SPAM || num_non_spam_words >= NUM_WORDS_IN_NON_SPAM) {
        return 1;
    }

    return 0;
}

int main() {
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    int is_spam_line;

    printf("Enter a line of text: ");
    fgets(line, MAX_LINE_LEN, stdin);

    is_spam_line = is_spam(line);

    if (is_spam_line) {
        printf("The line is likely spam.\n");
    } else {
        printf("The line is likely not spam.\n");
    }

    return 0;
}