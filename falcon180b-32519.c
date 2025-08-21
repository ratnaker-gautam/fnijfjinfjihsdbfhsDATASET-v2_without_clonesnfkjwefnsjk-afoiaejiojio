//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LENGTH];
    int i = 0;
    WordCount words[MAX_WORDS];

    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[i++] = tolower(ch);
        } else {
            word[i] = '\0';
            if (i > 0) {
                int j;
                for (j = 0; j < MAX_WORDS; j++) {
                    if (strcmp(word, words[j].word) == 0) {
                        words[j].count++;
                        break;
                    }
                }
                if (j == MAX_WORDS) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                    i++;
                }
            }
            i = 0;
        }
    }

    fclose(fp);

    printf("Word Count:\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}