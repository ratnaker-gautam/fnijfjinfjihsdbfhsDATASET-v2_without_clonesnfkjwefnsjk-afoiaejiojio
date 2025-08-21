//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare(const void *a, const void *b)
{
    return strcmp(*(char **)a, *(char **)b);
}

void spell_check(char *file_name)
{
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int num_words = 0;

    fp = fopen(file_name, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", file_name);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(fp);

    qsort(words, num_words, sizeof(Word), compare);

    printf("Misspelled words:\n");
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        exit(1);
    }

    spell_check(argv[1]);

    return 0;
}