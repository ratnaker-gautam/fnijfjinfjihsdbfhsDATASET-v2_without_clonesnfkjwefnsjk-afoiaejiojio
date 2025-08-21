//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
} word_t;

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    word_t words[MAX_WORDS];
    int num_words = 0;
    int i;

    fp = fopen("dictionary.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: dictionary file is too large.\n");
            fclose(fp);
            return 1;
        }

        words[num_words].english[0] = '\0';
        words[num_words].cat[0] = '\0';

        char *p = strtok(line, " ");
        while (p!= NULL) {
            if (strlen(p) >= MAX_WORD_LENGTH) {
                printf("Error: word is too long.\n");
                fclose(fp);
                return 1;
            }

            strcpy(words[num_words].english, p);
            strcpy(words[num_words].cat, "MEOW");

            num_words++;

            if (num_words >= MAX_WORDS) {
                printf("Error: dictionary file is too large.\n");
                fclose(fp);
                return 1;
            }

            p = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Enter a sentence to translate:\n");
    fgets(line, MAX_WORD_LENGTH, stdin);

    char *token = strtok(line, " ");
    while (token!= NULL) {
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

    return 0;
}