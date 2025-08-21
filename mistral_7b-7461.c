//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

int main(int argc, char **argv) {
    FILE *fp;
    Word words[MAX_WORDS];
    int num_words = 0;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    char line[1024];
    char *token;
    while (fgets(line, sizeof(line), fp) != NULL) {
        token = strtok(line, " \t.,;:!?\n");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Error: too many words\n");
                    fclose(fp);
                    return 1;
                }
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t.,;:!?\n");
        }
    }

    fclose(fp);

    printf("\nWord count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}