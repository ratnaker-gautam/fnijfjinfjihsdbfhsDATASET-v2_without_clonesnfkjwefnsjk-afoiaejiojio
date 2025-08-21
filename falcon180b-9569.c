//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

struct word_t {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    const struct word_t *word1 = a;
    const struct word_t *word2 = b;

    return strcmp(word1->word, word2->word);
}

int is_spam(const char *text) {
    char *words[MAX_WORDS];
    int num_words = 0;
    int spam_count = 0;

    char *token = strtok(text, ",.?!;:");
    while (token!= NULL) {
        if (num_words >= MAX_WORDS) {
            break;
        }

        int len = strlen(token);
        if (len > MAX_WORD_LEN) {
            len = MAX_WORD_LEN;
        }

        strcpy(words[num_words++], token);
        token = strtok(NULL, ",.?!;:");
    }

    qsort(words, num_words, sizeof(char*), compare_words);

    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i], "viagra") == 0 || strcmp(words[i], "cialis") == 0) {
            spam_count++;
        }
    }

    if (spam_count >= 2) {
        return 1;
    }

    return 0;
}

int main() {
    char text[1024];

    printf("Enter text to check for spam: ");
    fgets(text, sizeof(text), stdin);

    if (is_spam(text)) {
        printf("Spam detected!\n");
    } else {
        printf("No spam detected.\n");
    }

    return 0;
}