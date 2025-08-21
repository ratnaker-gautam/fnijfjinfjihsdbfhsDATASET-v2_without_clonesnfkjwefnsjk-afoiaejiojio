//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SPAM_THRESHOLD 5
#define MAX_WORD_LEN 10

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void print_spam_words(Word words[], int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (words[i].count >= SPAM_THRESHOLD) {
            printf("%s\n", words[i].word);
        }
    }
}

void read_words(char *input, Word words[], int *num_words) {
    char *word = strtok(input, " ");
    while (word != NULL) {
        int i;
        for (i = 0; i < *num_words; i++) {
            if (strcmp(words[i].word, word) == 0) {
                break;
            }
        }
        if (i == *num_words) {
            strcpy(words[*num_words].word, word);
            words[*num_words].count = 1;
            (*num_words)++;
        } else {
            words[i].count++;
        }
        word = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [input file]\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    char input[1024];
    Word words[1024];
    int num_words = 0;

    while (fgets(input, 1024, file) != NULL) {
        read_words(input, words, &num_words);
    }

    print_spam_words(words, num_words);

    fclose(file);

    return 0;
}