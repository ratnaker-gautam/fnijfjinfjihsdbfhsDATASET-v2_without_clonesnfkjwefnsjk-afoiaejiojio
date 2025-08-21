//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LINE_SIZE 1000

typedef struct {
    char *word;
    int count;
} WordCount;

void print_word_counts(WordCount *word_counts, int num_words) {
    printf("\nWord Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    WordCount word_counts[100];
    int num_words = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int word_index = find_word(word_counts, num_words, word);
            if (word_index == -1) {
                word_index = num_words;
                word_counts[num_words].word = strdup(word);
                word_counts[num_words].count = 1;
                num_words++;
            } else {
                word_counts[word_index].count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_counts(word_counts, num_words);

    return 0;
}

int find_word(WordCount *word_counts, int num_words, char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}