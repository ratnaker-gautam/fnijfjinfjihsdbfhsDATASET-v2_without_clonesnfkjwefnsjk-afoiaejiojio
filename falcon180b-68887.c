//Falcon-180B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64

typedef struct {
    char *word;
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *file;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount wc[100];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        char *token = strtok(line, " \t\n");
        while (token!= NULL) {
            if (num_words >= 100) {
                printf("Error: too many words.\n");
                exit(1);
            }
            strcpy(wc[num_words].word, token);
            wc[num_words].count = 1;
            num_words++;
            token = strtok(NULL, " \t\n");
        }
    }

    fclose(file);

    qsort(wc, num_words, sizeof(WordCount), compare);

    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", wc[i].word, wc[i].count);
    }

    return 0;
}