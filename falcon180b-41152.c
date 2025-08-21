//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_strings(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(WordCount *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_strings);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LEN];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LEN - 1) {
                len = MAX_WORD_LEN - 1;
            }
            strncpy(word_counts[num_words].word, word, len);
            word_counts[num_words].word[len] = '\0';
            word_counts[num_words].count = 1;
            num_words++;

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}