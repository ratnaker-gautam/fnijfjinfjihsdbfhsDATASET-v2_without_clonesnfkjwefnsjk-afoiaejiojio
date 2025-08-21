//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_word_counts(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return wc1->count - wc2->count;
}

int main() {
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount word_counts[MAX_WORD_COUNT];
    int num_word_counts = 0;
    int i;

    printf("Enter text:\n");
    fgets(line, MAX_LINE_LEN, stdin);
    line[strcspn(line, "\n")] = '\0';

    char *token = strtok(line, ",.?!;:");
    while (token!= NULL) {
        strcpy(word, token);
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        if (strlen(word) > 0) {
            int found = 0;
            for (i = 0; i < num_word_counts; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (num_word_counts == MAX_WORD_COUNT) {
                    printf("Too many distinct words.\n");
                    exit(1);
                }
                strcpy(word_counts[num_word_counts].word, word);
                word_counts[num_word_counts].count = 1;
                num_word_counts++;
            }
        }
        token = strtok(NULL, ",.?!;:");
    }

    qsort(word_counts, num_word_counts, sizeof(WordCount), compare_word_counts);

    printf("Word counts:\n");
    for (i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}