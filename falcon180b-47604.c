//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    int i, j, k;
    struct word_count words[MAX_WORDS];

    memset(words, 0, sizeof(words));

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LEN - 1) {
                    word[j++] = tolower(line[i++]);
                }
                word[j] = '\0';

                for (k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        break;
                    }
                }

                if (k == MAX_WORDS) {
                    strcpy(words[k].word, word);
                    words[k].count = 1;
                }
            }
            i++;
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}