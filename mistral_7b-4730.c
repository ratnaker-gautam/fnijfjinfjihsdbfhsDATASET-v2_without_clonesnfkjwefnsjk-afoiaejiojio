//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} Word;

int main(int argc, char **argv) {
    FILE *fp;
    Word words[MAX_WORDS];
    int num_words = 0;
    int i;
    char line[1024];
    char *token;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        token = strtok(line, " \t\n\r.,;:!?");
        while (token != NULL) {
            for (i = 0; i < num_words && strcmp(words[i].word, token) != 0; i++) {}
            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Error: Too many words in file.\n");
                    fclose(fp);
                    return 1;
                }
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            } else {
                words[i].count++;
            }
            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(fp);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}