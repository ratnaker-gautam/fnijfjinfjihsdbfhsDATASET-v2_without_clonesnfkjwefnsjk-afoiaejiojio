//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1024];
    char *word;
    int num_words = 0;
    struct word_count word_counts[100];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        num_words = 0;
        word = strtok(line, ",.!?:;\"'");

        while (word!= NULL) {
            if (strlen(word) > 0) {
                int i;
                for (i = 0; i < num_words; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }

                if (i == num_words) {
                    strncpy(word_counts[num_words].word, word, MAX_WORD_LEN);
                    word_counts[num_words].count = 1;
                    num_words++;
                }
            }

            word = strtok(NULL, ",.!?:;\"'");
        }
    }

    fclose(file);

    print_word_counts(word_counts, num_words);

    return 0;
}