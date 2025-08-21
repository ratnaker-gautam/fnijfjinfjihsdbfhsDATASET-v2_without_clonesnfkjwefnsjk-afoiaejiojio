//Falcon-180B DATASET v1.0 Category: Educational ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int word_compare(const void *a, const void *b) {
    const struct Word *word1 = a;
    const struct Word *word2 = b;
    return strcasecmp(word1->word, word2->word);
}

int main() {
    char input_text[1000000];
    char word[MAX_WORD_LENGTH];
    char *token;
    struct Word word_list[MAX_WORDS];
    int num_words = 0;
    int i, j;

    printf("Enter a block of text:\n");
    fgets(input_text, sizeof(input_text), stdin);

    token = strtok(input_text, " \t\n\r\f\v.");
    while (token!= NULL) {
        strcpy(word, token);
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
                break;
            }
        }

        for (i = 0; i < num_words; i++) {
            if (strcmp(word_list[i].word, word) == 0) {
                word_list[i].count++;
                break;
            }
        }

        if (i == num_words) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words in input.\n");
                exit(1);
            }

            strcpy(word_list[num_words].word, word);
            word_list[num_words].count = 1;
            num_words++;
        }

        token = strtok(NULL, " \t\n\r\f\v.");
    }

    qsort(word_list, num_words, sizeof(struct Word), word_compare);

    printf("Frequency of words:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s : %d\n", word_list[i].word, word_list[i].count);
    }

    return 0;
}