//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char *word;
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *) a;
    WordCount *wc2 = (WordCount *) b;

    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *word;
    WordCount *word_counts = NULL;
    int num_words = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        num_words = 0;
        word_counts = NULL;

        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            num_words++;

            WordCount *wc = malloc(sizeof(WordCount));
            if (wc == NULL) {
                printf("Error allocating memory.\n");
                exit(1);
            }

            wc->word = strdup(word);
            wc->count = 1;

            WordCount *found = bsearch(wc, word_counts, num_words, sizeof(WordCount), compare_words);
            if (found == NULL) {
                word_counts = realloc(word_counts, (num_words + 1) * sizeof(WordCount));
                if (word_counts == NULL) {
                    printf("Error allocating memory.\n");
                    exit(1);
                }

                memcpy(word_counts + num_words - 1, wc, sizeof(WordCount));
            } else {
                free(found->word);
                found->count++;
                free(wc);
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(word_counts, num_words, sizeof(WordCount), compare_words);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    free(word_counts);

    return 0;
}