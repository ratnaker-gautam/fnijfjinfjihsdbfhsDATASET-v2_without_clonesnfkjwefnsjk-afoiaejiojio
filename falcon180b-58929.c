//Falcon-180B DATASET v1.0 Category: Educational ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void word_count(char *filename, WordCount *word_counts) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    char *token = strtok(NULL, ",.?!;:");
    while (token!= NULL) {
        strcpy(word, token);
        token = strtok(NULL, ",.?!;:");

        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }

        if (i == MAX_WORDS) {
            printf("Warning: maximum number of unique words reached\n");
        }
    }

    fclose(file);
}

void print_word_counts(WordCount *word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    word_count(argv[1], word_counts);
    print_word_counts(word_counts);

    return 0;
}