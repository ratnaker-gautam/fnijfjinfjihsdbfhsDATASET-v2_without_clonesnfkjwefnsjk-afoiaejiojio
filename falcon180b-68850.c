//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 1000
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(char *filename, WordCount *word_counts, int count) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, " \t\n\r\f\v.,!?;:\"'()[]{}<>");
        while (word!= NULL) {
            if (count >= MAX_WORD_COUNT) {
                printf("Error: too many words in file\n");
                exit(1);
            }
            strcpy(word_counts[count].word, word);
            word_counts[count].count = 1;
            count++;
            word = strtok(NULL, " \t\n\r\f\v.,!?;:\"'()[]{}<>");
        }
    }

    fclose(file);
}

void print_word_counts(WordCount *word_counts, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    WordCount word_counts[MAX_WORD_COUNT];
    int count = 0;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    read_file(argv[1], word_counts, count);
    print_word_counts(word_counts, count);

    return 0;
}