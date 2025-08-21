//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

typedef struct word_t {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    const Word *word1 = (const Word *)a;
    const Word *word2 = (const Word *)b;
    return strcmp(word1->word, word2->word);
}

int is_spam(const char *message) {
    int word_count = 0;
    Word words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    char *token = strtok(message, " ");
    while (token!= NULL && word_count < MAX_WORDS) {
        int length = strlen(token);
        if (length >= MIN_WORD_LENGTH && length <= MAX_WORD_LENGTH) {
            strcpy(words[word_count].word, token);
            words[word_count].count++;
            word_count++;
        }
        token = strtok(NULL, " ");
    }

    qsort(words, word_count, sizeof(Word), compare_words);

    int spam_count = 0;
    for (int i = 0; i < word_count; i++) {
        if (words[i].count > 1) {
            spam_count++;
        }
    }

    return spam_count > 0;
}

int main() {
    char message[1000];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);
    if (is_spam(message)) {
        printf("This message is spam.\n");
    } else {
        printf("This message is not spam.\n");
    }
    return 0;
}