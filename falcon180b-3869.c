//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LENGTH];
    int i, j, k, word_count = 0;
    WordCount words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    memset(words, 0, sizeof(WordCount) * MAX_WORDS);

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            k = 0;
            while ((ch = fgetc(fp))!= EOF && isalnum(ch)) {
                if (k < MAX_WORD_LENGTH - 1) {
                    word[k++] = tolower(ch);
                }
            }
            word[k] = '\0';

            // Check if the word is already in the array
            for (i = 0; i < word_count; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            // If the word is not found, add it to the array
            if (i == word_count) {
                strcpy(words[word_count].word, word);
                words[word_count].count = 1;
                word_count++;
            }
        }
    }

    fclose(fp);

    // Print the word count for each word
    printf("Word Count:\n");
    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}