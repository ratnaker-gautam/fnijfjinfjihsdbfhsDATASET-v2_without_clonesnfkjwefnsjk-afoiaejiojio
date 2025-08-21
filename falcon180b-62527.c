//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 64
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

void countWords(char *filename) {
    FILE *file;
    char *line = NULL;
    size_t line_size = 0;
    char *word = NULL;
    size_t word_size = 0;
    WordCount *word_counts = NULL;
    int num_words = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    word_counts = malloc(sizeof(WordCount) * 100000);

    while ((getline(&line, &line_size, file))!= -1) {
        num_words = 0;
        word = strtok(line, ",.!?;:\"'()[]{}<>");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    qsort(word_counts, num_words, sizeof(WordCount), compareWords);

    printf("Word\t\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    free(line);
    free(word);
    free(word_counts);
    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    countWords(argv[1]);
    return 0;
}