//Falcon-180B DATASET v1.0 Category: Data mining ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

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
    char line[100];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    struct word_count word_counts[MAX_WORDS];

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        int i, j;

        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcpy(word, "");
                j = i;

                while (isalpha(line[j])) {
                    strcat(word, line[j]);
                    j++;
                }

                if (strlen(word) > 0) {
                    for (int k = 0; k < num_words; k++) {
                        if (strcmp(word_counts[k].word, word) == 0) {
                            word_counts[k].count++;
                            break;
                        }
                    }

                    if (num_words == MAX_WORDS) {
                        printf("Maximum number of words reached.\n");
                        break;
                    } else {
                        strcpy(word_counts[num_words].word, word);
                        word_counts[num_words].count = 1;
                        num_words++;
                    }
                }
            }
        }
    }

    fclose(input_file);

    qsort(word_counts, num_words, sizeof(struct word_count), compare_word_counts);

    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}