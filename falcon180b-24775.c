//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3

struct word_info {
    char *word;
    int frequency;
};

int compare_word_info(const void *a, const void *b) {
    const struct word_info *info_a = (const struct word_info *)a;
    const struct word_info *info_b = (const struct word_info *)b;

    return strcmp(info_a->word, info_b->word);
}

int is_spam(const char *text) {
    int num_spam_words = 0;
    int total_words = 0;

    char *words[MAX_WORDS];
    int word_count = 0;

    char *token = strtok(text, " \t\r\n\f\v,.?!:;\"'");
    while (token!= NULL) {
        if (strlen(token) >= MIN_WORD_LENGTH) {
            if (word_count >= MAX_WORDS) {
                break;
            }

            words[word_count] = strdup(token);
            word_count++;
        }

        total_words++;

        num_spam_words += is_spam_word(token);

        token = strtok(NULL, " \t\r\n\f\v,.?!:;\"'");
    }

    if (num_spam_words >= total_words / 2) {
        return 1;
    } else {
        return 0;
    }
}

int is_spam_word(const char *word) {
    int i;

    for (i = 0; i < strlen(word); i++) {
        if (isupper(word[i])) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char text[] = "Make money fast! Buy now! Limited time offer!";

    if (is_spam(text)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}