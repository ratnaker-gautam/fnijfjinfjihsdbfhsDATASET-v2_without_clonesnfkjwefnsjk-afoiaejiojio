//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word_t {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void *a, const void *b) {
    const struct word_t *word_a = a;
    const struct word_t *word_b = b;

    return strcmp(word_a->word, word_b->word);
}

int main() {
    char input_text[100000];
    char word[MAX_WORD_LENGTH];
    char *token;
    int word_count = 0;
    int spam_count = 0;
    struct word_t words[MAX_WORDS];

    printf("Enter the text to analyze for spam:\n");
    fgets(input_text, sizeof(input_text), stdin);

    token = strtok(input_text, " ");
    while (token!= NULL) {
        if (word_count >= MAX_WORDS) {
            printf("Error: Maximum number of words reached.\n");
            exit(1);
        }

        strcpy(words[word_count].word, token);
        words[word_count].frequency = 1;
        word_count++;

        token = strtok(NULL, " ");
    }

    qsort(words, word_count, sizeof(struct word_t), compare_words);

    for (int i = 0; i < word_count; i++) {
        if (words[i].frequency > 3) {
            spam_count++;
        }
    }

    if (spam_count >= 3) {
        printf("The text is likely spam.\n");
    } else {
        printf("The text is likely not spam.\n");
    }

    return 0;
}