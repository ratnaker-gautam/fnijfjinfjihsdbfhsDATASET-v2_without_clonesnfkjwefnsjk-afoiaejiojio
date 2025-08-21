//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 20000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[256];
    char word[MAX_WORD_LEN];
    WordCount dict[MAX_WORDS];
    int dict_size = 0;

    fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open dictionary file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        int len = strlen(line);
        if (len > MAX_WORD_LEN) {
            printf("Error: dictionary word too long.\n");
            exit(1);
        }
        strcpy(word, line);
        dict[dict_size] = (WordCount) {.word = word,.count = 1 };
        dict_size++;
    }
    fclose(fp);

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        int len = strlen(line);
        char *p = line;
        while ((p = strpbrk(p, ".,!?;:\"'"))!= NULL) {
            *p = '\0';
            if (strlen(p) > MAX_WORD_LEN) {
                printf("Error: input word too long.\n");
                exit(1);
            }
            p++;
        }
        if (strlen(p) > MAX_WORD_LEN) {
            printf("Error: input word too long.\n");
            exit(1);
        }
        strcpy(word, p);

        WordCount *match = NULL;
        for (int i = 0; i < dict_size; i++) {
            if (strcmp(dict[i].word, word) == 0) {
                match = &dict[i];
                break;
            }
        }

        if (match == NULL) {
            printf("Unknown word: %s\n", word);
        } else {
            match->count++;
        }
    }

    fclose(fp);

    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    for (int i = 0; i < dict_size; i++) {
        fprintf(fp, "%s: %d\n", dict[i].word, dict[i].count);
    }

    fclose(fp);
    return 0;
}