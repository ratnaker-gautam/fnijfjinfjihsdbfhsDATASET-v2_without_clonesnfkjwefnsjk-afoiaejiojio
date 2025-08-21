//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct WordCounter {
    char word[MAX_WORDS];
    int count;
};

int main() {
    FILE *fp;
    char line[100];
    struct WordCounter words[MAX_WORDS];
    int numWords = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, 100, fp)!= NULL) {
        int len = strlen(line);
        int i = 0;
        while (i < len) {
            if (isalpha(line[i])) {
                int j = 0;
                while (isalpha(line[i])) {
                    words[numWords].word[j++] = tolower(line[i++]);
                }
                words[numWords].word[j] = '\0';
                words[numWords].count = 1;
                numWords++;
            } else {
                i++;
            }
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}