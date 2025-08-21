//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} Word;

int main() {
    FILE *fp;
    char line[100];
    int count = 0;
    Word words[MAX_WORDS];

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_WORDS) {
            printf("Dictionary is full.\n");
            break;
        }
        char *token = strtok(line, ",");
        if (token == NULL) {
            continue;
        }
        Word w;
        w.english = strdup(token);
        token = strtok(NULL, ",");
        if (token == NULL) {
            printf("Invalid dictionary entry: %s\n", line);
            continue;
        }
        w.cat = strdup(token);
        words[count++] = w;
    }

    fclose(fp);

    char input[100];
    printf("Enter a sentence to translate:\n");
    fgets(input, sizeof(input), stdin);

    char *token = strtok(input, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < count; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }
        if (i == count) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}