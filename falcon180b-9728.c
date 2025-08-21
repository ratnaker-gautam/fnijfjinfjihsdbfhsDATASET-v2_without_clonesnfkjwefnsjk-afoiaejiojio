//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
} word_t;

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char *token;
    word_t words[MAX_WORDS];
    int num_words = 0;

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;
        strcpy(words[num_words].english, token);
        token = strtok(NULL, " ");
        if (token == NULL)
            continue;
        strcpy(words[num_words].cat, token);
        num_words++;
    }

    fclose(fp);

    while (1) {
        printf("Enter a sentence to translate or type 'quit' to exit:\n");
        fgets(line, MAX_WORD_LENGTH, stdin);
        token = strtok(line, " ");
        if (token == NULL || strcmp(token, "quit") == 0)
            break;
        for (int i = 0; i < num_words; i++) {
            if (strcmp(words[i].english, token) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }
    }

    return 0;
}