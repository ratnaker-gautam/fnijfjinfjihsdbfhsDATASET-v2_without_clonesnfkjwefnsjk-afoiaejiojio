//Falcon-180B DATASET v1.0 Category: Data mining ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, k, l;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        j = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                word[j] = tolower(line[i]);
                j++;
            }
            i++;
        }
        word[j] = '\0';
        l = strlen(word);
        if (l > 0 && l <= MAX_WORD_LENGTH) {
            for (k = 0; k < num_words; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    break;
                }
            }
            if (k == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}