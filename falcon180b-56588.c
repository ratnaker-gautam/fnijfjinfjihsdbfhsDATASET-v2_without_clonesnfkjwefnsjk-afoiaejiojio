//Falcon-180B DATASET v1.0 Category: Text processing ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 512
#define MAX_WORD_SIZE 64

typedef struct {
    char *word;
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    WordCount word_counts[100];
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *token = strtok(line, ",.?!:;\"'");
        while (token!= NULL) {
            if (num_words >= 100) {
                printf("Error: too many words in file\n");
                fclose(file);
                return 1;
            }
            strncpy(word_counts[num_words].word, token, MAX_WORD_SIZE - 1);
            word_counts[num_words].word[MAX_WORD_SIZE - 1] = '\0';
            word_counts[num_words].count = 1;
            num_words++;
            token = strtok(NULL, ",.?!:;\"'");
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compareWords);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(file);
    return 0;
}