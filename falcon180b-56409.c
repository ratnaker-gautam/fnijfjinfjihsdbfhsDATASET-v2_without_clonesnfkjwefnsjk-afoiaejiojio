//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_word(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void load_words(struct word *words) {
    FILE *file = fopen("words.txt", "r");
    char line[MAX_WORD_LENGTH];

    if (file == NULL) {
        printf("Error loading words\n");
        exit(1);
    }

    int num_words = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, " \n\r\t");
        if (word!= NULL && strlen(word) >= MIN_WORD_LENGTH && strlen(word) <= MAX_WORD_LENGTH) {
            strcpy(words[num_words].word, word);
            words[num_words].count = 0;
            num_words++;
        }
    }

    fclose(file);
    qsort(words, num_words, sizeof(struct word), compare_word);
}

int is_spam(const char *message, struct word *words) {
    int num_spam_words = 0;
    int num_words = 0;

    char *token = strtok(message, " \n\r\t");
    while (token!= NULL) {
        num_words++;
        struct word *word = bsearch(token, words, MAX_WORDS, sizeof(struct word), compare_word);
        if (word!= NULL) {
            word->count++;
        } else {
            struct word new_word = {.word = token,.count = 1};
            words[MAX_WORDS - 1] = new_word;
        }

        if (word!= NULL && word->count >= 3) {
            num_spam_words++;
        }

        token = strtok(NULL, " \n\r\t");
    }

    return num_spam_words >= 3? 1 : 0;
}

int main() {
    struct word words[MAX_WORDS];
    load_words(words);

    char message[1000];
    printf("Enter message: ");
    fgets(message, sizeof(message), stdin);

    int result = is_spam(message, words);

    if (result) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }

    return 0;
}