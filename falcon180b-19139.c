//Falcon-180B DATASET v1.0 Category: Educational ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct Word words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, 1000, file)!= NULL) {
        i = 0;
        while (i < strlen(line)) {
            j = 0;
            while (j < strlen(line) && isalnum(line[j])) {
                if (isalpha(line[j])) {
                    word[j] = tolower(line[j]);
                } else {
                    word[j] = line[j];
                }
                j++;
            }
            word[j] = '\0';

            for (int k = 0; k < numWords; k++) {
                if (strcmp(word, words[k].word) == 0) {
                    words[k].count++;
                    break;
                }
            }

            if (numWords == MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int k = 0; k < numWords; k++) {
        printf("%s\t%d\n", words[k].word, words[k].count);
    }

    return 0;
}