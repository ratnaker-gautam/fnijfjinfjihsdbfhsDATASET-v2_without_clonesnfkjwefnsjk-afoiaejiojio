//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50
#define LINE_LEN 1024

typedef struct {
    char word[WORD_LEN];
    int count;
} Word;

Word words[MAX_WORDS];

int main() {
    FILE *file;
    char line[LINE_LEN];
    int num_words = 0;

    if ((file = fopen("input.txt", "r")) == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, LINE_LEN, file)) {
        char *token = strtok(line, " .,?!:;()[]{}");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words < MAX_WORDS) {
                    strcpy(words[num_words].word, token);
                    words[num_words].count = 1;
                    num_words++;
                } else {
                    printf("Warning: Reached maximum number of words.\n");
                }
            }
            token = strtok(NULL, " .,?!:;()[]{}");
        }
    }

    fclose(file);

    printf("\nText Summary:\n");
    int top = 0;
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > top) {
            top = words[i].count;
            printf("%d %s\n", words[i].count, words[i].word);
        }
    }

    return EXIT_SUCCESS;
}