//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 100000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    int num_words = 0;
    struct word_count *word_counts = (struct word_count *)malloc(MAX_NUM_WORDS * sizeof(struct word_count));
    if (word_counts == NULL) {
        printf("Error allocating memory for word counts\n");
        fclose(file);
        return 1;
    }
    memset(word_counts, 0, MAX_NUM_WORDS * sizeof(struct word_count));

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; ++i) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words == MAX_NUM_WORDS) {
                    printf("Error: too many unique words\n");
                    fclose(file);
                    free(word_counts);
                    return 1;
                }
                strncpy(word_counts[num_words].word, word, MAX_WORD_LENGTH);
                word_counts[num_words].count = 1;
                ++num_words;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    qsort(word_counts, num_words, sizeof(struct word_count), compare_strings);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; ++i) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    free(word_counts);
    return 0;
}