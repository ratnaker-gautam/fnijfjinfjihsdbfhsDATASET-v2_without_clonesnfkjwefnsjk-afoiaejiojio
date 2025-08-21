//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LENGTH];
    int i, j, k, n, m, count = 0;
    WordFrequency words[MAX_WORDS];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].frequency = 0;
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            count = 1;

            while ((ch = fgetc(fp))!= EOF && isalnum(ch)) {
                if (isalpha(ch)) {
                    word[count++] = tolower(ch);
                }
            }

            word[count] = '\0';

            for (j = 0; j < MAX_WORDS; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].frequency++;
                    break;
                }
            }

            if (j == MAX_WORDS) {
                for (k = 0; k < MAX_WORDS; k++) {
                    if (words[k].frequency == 0) {
                        strcpy(words[k].word, word);
                        words[k].frequency = 1;
                        break;
                    }
                }
            }
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s\t%d\n", words[i].word, words[i].frequency);
        }
    }

    return 0;
}