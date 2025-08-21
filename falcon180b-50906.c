//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    WordCount word_counts[MAX_WORD_SIZE];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORD_SIZE) {
                    printf("Error: too many unique words in file\n");
                    fclose(file);
                    return 1;
                }
                word_counts[num_words].word = strdup(word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}