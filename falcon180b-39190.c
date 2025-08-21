//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: imaginative
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000 // Maximum number of words to store
#define MAX_WORD_LENGTH 50 // Maximum length of a word

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int i = 0;
    int j = 0;
    struct word_count words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[i] = tolower(ch);
            i++;
        } else if (i > 0) {
            word[i] = '\0';
            j++;
            if (j >= MAX_WORDS) {
                printf("Maximum number of words reached\n");
                exit(1);
            }
            strcpy(words[j].word, word);
            words[j].count = 1;
            i = 0;
        }
    }

    if (i > 0) {
        word[i] = '\0';
        j++;
        if (j >= MAX_WORDS) {
            printf("Maximum number of words reached\n");
            exit(1);
        }
        strcpy(words[j].word, word);
        words[j].count = 1;
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int k = 0; k < j; k++) {
        printf("%s\t%d\n", words[k].word, words[k].count);
    }

    return 0;
}