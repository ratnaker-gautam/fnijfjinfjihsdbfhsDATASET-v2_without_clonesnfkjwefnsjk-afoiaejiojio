//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char english[MAX_WORDS];
    char french[MAX_WORDS];
} word_pair;

void load_words(word_pair words[]) {
    FILE *fp;
    char line[100];
    char *token;
    int i = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(words[i].english, token);
            strcpy(words[i].french, "");
            i++;
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);
}

void save_words(word_pair words[]) {
    FILE *fp;
    int i;

    fp = fopen("words.txt", "w");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return;
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (strlen(words[i].english) > 0) {
            fprintf(fp, "%s %s\n", words[i].english, words[i].french);
        }
    }

    fclose(fp);
}

int main() {
    char input[100];
    char *token;
    word_pair words[MAX_WORDS];
    int i, j;

    load_words(words);

    while (1) {
        printf("Enter a sentence to translate: ");
        fgets(input, sizeof(input), stdin);

        token = strtok(input, " ");
        while (token!= NULL) {
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(token, words[i].english) == 0) {
                    printf("%s ", words[i].french);
                    break;
                }
            }

            if (i == MAX_WORDS) {
                printf("%s ", token);
            }

            token = strtok(NULL, " ");
        }

        printf("\n");
    }

    return 0;
}