//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 200

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void process_line(char* line, WordCount* word_counts, int num_word_counts) {
    char* word = strtok(line, ",.?!;:-_\"'");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_word_counts; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_word_counts) { // new word
            if (num_word_counts >= MAX_WORDS) {
                printf("Too many words.\n");
                exit(1);
            }
            strcpy(word_counts[num_word_counts].word, word);
            word_counts[num_word_counts].count = 1;
            num_word_counts++;
        }
        word = strtok(NULL, ",.?!;:-_\"'");
    }
}

void print_word_counts(WordCount* word_counts, int num_word_counts) {
    printf("Word counts:\n");
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORDS];
    int num_word_counts = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, word_counts, num_word_counts);
    }

    fclose(file);

    print_word_counts(word_counts, num_word_counts);

    return 0;
}