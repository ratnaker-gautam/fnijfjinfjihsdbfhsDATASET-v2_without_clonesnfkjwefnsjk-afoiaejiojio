//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char english[MAX_WORD_LENGTH];
    char cat[MAX_WORD_LENGTH];
};

int main() {
    FILE *fp;
    char line[100];
    int count = 0;
    struct word words[MAX_WORDS];

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_WORDS) {
            printf("Dictionary is full\n");
            break;
        }

        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strlen(token) <= MAX_WORD_LENGTH) {
                strcpy(words[count].english, token);
                strcpy(words[count].cat, "");
                count++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    while (1) {
        printf("Enter a sentence: ");
        fgets(line, sizeof(line), stdin);

        char *sentence = strtok(line, " \t\n\r\f\v");
        while (sentence!= NULL) {
            int i;
            for (i = 0; i < count; i++) {
                if (strcmp(sentence, words[i].english) == 0) {
                    printf("%s -> %s\n", sentence, words[i].cat);
                    break;
                }
            }

            if (i == count) {
                printf("Unknown word: %s\n", sentence);
            }

            sentence = strtok(NULL, " \t\n\r\f\v");
        }
    }

    return 0;
}