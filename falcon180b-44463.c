//Falcon-180B DATASET v1.0 Category: Text processing ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char word[MAX_LINE_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount word_counts[100];
    int num_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\r\n\f\v");

        while (word!= NULL) {
            int index = 0;

            for (int i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    index = i;
                    break;
                }
            }

            if (index == 0) {
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            } else {
                word_counts[index].count++;
            }

            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}