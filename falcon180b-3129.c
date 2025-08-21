//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} word_t;

int compare_words(const void* a, const void* b) {
    word_t* word1 = (word_t*)a;
    word_t* word2 = (word_t*)b;

    return strcmp(word1->word, word2->word);
}

void word_count(FILE* file, word_t* words, int num_words) {
    char line[MAX_LINE_SIZE];
    char* token = NULL;
    int i = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        token = strtok(line, ",.!?;:");

        while (token!= NULL) {
            if (i < num_words) {
                strcpy(words[i].word, token);
                words[i].count = 1;
                i++;
            } else {
                printf("Error: Too many words!\n");
                exit(1);
            }

            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(words, num_words, sizeof(word_t), compare_words);
}

void print_word_count(word_t* words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Error: Invalid number of arguments!\n");
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Unable to open file!\n");
        exit(1);
    }

    word_t words[NUM_WORDS];
    int num_words = 0;

    word_count(file, words, NUM_WORDS);
    print_word_count(words, num_words);

    return 0;
}