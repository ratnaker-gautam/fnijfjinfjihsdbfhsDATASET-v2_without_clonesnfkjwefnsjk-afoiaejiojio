//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    char *word;
    struct word_count *word_counts;
    int num_words = 0;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read words from input file
    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                return 1;
            }
            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    // Sort words alphabetically
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    // Print word frequency count
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    // Close input file
    fclose(input_file);

    return 0;
}