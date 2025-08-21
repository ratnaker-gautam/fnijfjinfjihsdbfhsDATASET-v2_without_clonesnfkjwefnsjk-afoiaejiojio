//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (isupper((unsigned char)str[i])) {
            str[i] += 32;
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    Word words[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int num_words = 0;
    char line[1024];
    char *token;

    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        token = strtok(line, " \t\n.,;:!?(){}[]");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words && strcmp(words[i].word, token); i++);
            if (i < num_words) {
                words[i].count++;
            } else {
                if (num_words >= MAX_WORDS) {
                    printf("Warning: reached maximum number of words\n");
                    break;
                }
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n.,;:!?(){}[]");
        }
    }

    fclose(file);

    printf("\nWord\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}