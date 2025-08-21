//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    WordCount words[MAX_WORDS];
    int num_words = 0;
    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " .,\n\t");
        while (word != NULL) {
            int index = -1;
            for (int i = 0; i < num_words; ++i) {
                if (strcmp(words[i].word, word) == 0) {
                    index = i;
                    break;
                }
            }

            if (index >= 0) {
                words[index].count++;
            } else {
                if (num_words >= MAX_WORDS) {
                    printf("Max number of words reached\n");
                    fclose(file);
                    return 1;
                }

                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }

            word = strtok(NULL, " .,\n\t");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; ++i) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}