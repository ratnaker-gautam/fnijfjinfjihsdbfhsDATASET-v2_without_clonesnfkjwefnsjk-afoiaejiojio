//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: thoughtful
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE* fp;
    char line[1024];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i, j;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        while (i < strlen(line)) {
            if (isspace(line[i])) {
                line[i] = '\0';
            } else if (isalpha(line[i])) {
                j = 0;
                while (i < strlen(line) && isalpha(line[i])) {
                    word[j++] = tolower(line[i++]);
                }
                word[j] = '\0';
                for (int k = 0; k < numWords; k++) {
                    if (strcmp(word, words[k].word) == 0) {
                        words[k].count++;
                        break;
                    }
                }
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many words.\n");
                    fclose(fp);
                    return 1;
                } else {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            i++;
        }
    }

    fclose(fp);

    printf("Word Count:\n");
    for (int k = 0; k < numWords; k++) {
        printf("%s: %d\n", words[k].word, words[k].count);
    }

    return 0;
}