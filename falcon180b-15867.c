//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int word_compare(const void *a, const void *b) {
    const Word *w1 = a;
    const Word *w2 = b;
    return strcmp(w1->word, w2->word);
}

int is_spam(const char *message) {
    FILE *fp = fopen("spam_words.txt", "r");
    if (fp == NULL) {
        printf("Error opening spam_words.txt\n");
        return -1;
    }

    Word words[MAX_WORDS];
    int num_words = 0;

    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        strcpy(words[num_words].word, line);
        words[num_words].count = 0;
        ++num_words;
    }

    fclose(fp);

    qsort(words, num_words, sizeof(Word), word_compare);

    char *tokens = strtok(message, " ");
    while (tokens!= NULL) {
        int i;
        for (i = 0; i < num_words; ++i) {
            if (strcasecmp(tokens, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        tokens = strtok(NULL, " ");
    }

    int total_spam_words = 0;
    for (int i = 0; i < num_words; ++i) {
        if (words[i].count > 0) {
            total_spam_words += words[i].count;
        }
    }

    if (total_spam_words > 0) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    char message[MAX_WORD_LEN];
    printf("Enter a message to check for spam:\n");
    fgets(message, MAX_WORD_LEN, stdin);

    if (is_spam(message)) {
        printf("Message is spam\n");
    } else {
        printf("Message is not spam\n");
    }

    return 0;
}