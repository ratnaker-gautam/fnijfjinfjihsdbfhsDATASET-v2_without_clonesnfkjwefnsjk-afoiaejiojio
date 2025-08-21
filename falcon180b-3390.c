//Falcon-180B DATASET v1.0 Category: Data mining ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_word_counts(const void *a, const void *b) {
    const struct word_count *wc1 = a;
    const struct word_count *wc2 = b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *input_file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    struct word_count word_counts[MAX_WORDS];

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, input_file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            strcpy(word, token);
            token = strtok(NULL, ",.?!;:");

            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Error: Too many unique words\n");
                    exit(1);
                }

                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(word_counts, num_words, sizeof(struct word_count), compare_word_counts);

    printf("Word counts:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}