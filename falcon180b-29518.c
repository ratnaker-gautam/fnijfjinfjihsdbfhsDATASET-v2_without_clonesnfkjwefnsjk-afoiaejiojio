//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
};

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];
    int num_words = 0;

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        if (num_words == MAX_WORDS) {
            printf("Error: dictionary is too large.\n");
            return 1;
        }

        char *token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(words[num_words].english, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            words[num_words].cat[0] = '\0';
        } else {
            strcpy(words[num_words].cat, token);
        }

        num_words++;
    }

    fclose(fp);

    char input[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a sentence to translate: ");
        fgets(input, MAX_WORD_LENGTH, stdin);

        char *token = strtok(input, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].english) == 0) {
                    printf("%s ", words[i].cat);
                    break;
                }
            }

            if (i == num_words) {
                printf("%s ", token);
            }

            token = strtok(NULL, " ");
        }

        printf("\n");
    }

    return 0;
}