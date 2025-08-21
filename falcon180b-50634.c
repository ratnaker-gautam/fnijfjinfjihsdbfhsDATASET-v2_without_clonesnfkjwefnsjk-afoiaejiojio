//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100000
#define MAX_CHARS 100

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void count_words(char *str, WordCount *word_counts, int num_words) {
    char *word = strtok(str, " ");
    while (word!= NULL && num_words > 0) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_words) {
            if (num_words >= MAX_CHARS) {
                printf("Error: too many words.\n");
                exit(1);
            }
            word_counts[num_words].word = strdup(word);
            word_counts[num_words].count = 1;
            num_words++;
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_strings);
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_SIZE];
    char *filename = "input.txt";
    WordCount word_counts[MAX_CHARS];
    int num_words = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_SIZE, file)!= NULL) {
        count_words(line, word_counts, num_words);
    }

    fclose(file);
    print_word_counts(word_counts, num_words);

    return 0;
}