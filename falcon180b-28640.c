//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *fp;
    char ch;
    int i, j, k, word_count = 0;
    char word[MAX_WORD_LENGTH];
    struct word words[MAX_WORDS];

    if (argc < 2) {
        printf("Please provide a filename as an argument.\n");
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            k = 0;
            while (k < MAX_WORD_LENGTH && (ch = fgetc(fp))!= EOF && isalnum(ch)) {
                word[k++] = tolower(ch);
            }
            word[k] = '\0';

            for (i = 0; i < word_count; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == word_count) {
                if (word_count >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            }
        } else if (isspace(ch)) {
            word[0] = '\0';
        }
    }

    printf("Total number of words: %d\n", word_count);

    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(fp);
    return 0;
}