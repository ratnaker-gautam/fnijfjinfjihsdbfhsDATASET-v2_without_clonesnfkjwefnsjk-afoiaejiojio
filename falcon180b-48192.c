//Falcon-180B DATASET v1.0 Category: Error handling ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Error: Please provide a filename as an argument.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_SIZE];
    char *token = NULL;
    WordCount words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                fclose(file);
                return 1;
            }

            WordCount *word_count = &words[num_words];
            word_count->word = strdup(token);
            word_count->count = 1;

            num_words++;

            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    int total_words = 0;
    for (int i = 0; i < num_words; i++) {
        total_words += words[i].count;
    }

    printf("Total number of words: %d\n", total_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }

    return 0;
}