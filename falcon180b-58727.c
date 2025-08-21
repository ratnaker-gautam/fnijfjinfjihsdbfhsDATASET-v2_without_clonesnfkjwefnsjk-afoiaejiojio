//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *x = (WordCount *) a;
    WordCount *y = (WordCount *) b;
    return strcmp(x->word, y->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    char *word;
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        word = line;
        while (*word!= '\0') {
            if (isalpha(*word)) {
                if (num_words >= MAX_WORD_COUNT) {
                    printf("Maximum word count reached.\n");
                    break;
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word++;
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compare);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(file);
    return 0;
}