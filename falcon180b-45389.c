//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

void count_words(const char* filename, word_count_t* word_counts, int num_words) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char line[1024];
    bool first_word = true;
    while (fgets(line, sizeof(line), file)!= NULL) {
        int word_count = 0;
        char* word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (strlen(word) <= MAX_WORD_LENGTH) {
                if (first_word) {
                    strcpy(word_counts[word_count].word, word);
                    first_word = false;
                } else {
                    strcpy(word_counts[word_count].word, word);
                }
                word_counts[word_count].count++;
                word_count++;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);
}

void print_word_counts(const word_count_t* word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        if (strlen(word_counts[i].word) > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    word_count_t word_counts[MAX_WORDS];
    int num_words = 0;

    count_words(argv[1], word_counts, MAX_WORDS);
    print_word_counts(word_counts, num_words);

    return 0;
}