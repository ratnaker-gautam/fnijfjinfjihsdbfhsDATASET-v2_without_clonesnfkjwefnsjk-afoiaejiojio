//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 20

struct word_count {
    char word[WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[1000];
    char word[WORD_LENGTH];
    int i, j, k;
    struct word_count words[MAX_WORDS];

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i + j]) && j < WORD_LENGTH - 1) {
                    word[j] = tolower(line[i + j]);
                    j++;
                }
                word[j] = '\0';

                for (k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(word, words[k].word) == 0) {
                        words[k].count++;
                        break;
                    }
                }

                if (k == MAX_WORDS) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                    i++;
                }
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}