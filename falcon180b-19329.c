//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000
#define MAX_WORD_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int count = 0;
    WordCount words[MAX_WORD_COUNT];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        int j = 0;
        int k = 0;

        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                word[j] = tolower(line[i]);
                j++;
            }
            i++;
        }

        word[j] = '\0';

        for (k = 0; k < count; k++) {
            if (strcmp(words[k].word, word) == 0) {
                words[k].count++;
                break;
            }
        }

        if (k == count) {
            strcpy(words[count].word, word);
            words[count].count = 1;
            count++;
        }
    }

    fclose(file);

    printf("Word\t\tFrequency\n");

    for (int i = 0; i < count; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}