//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: careful
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int maxWordLength = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                if (numWords == MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }
                words[numWords].word[0] = toupper(line[i]);
                int j = 1;
                while (isalpha(line[i + j]) && j < MAX_WORD_LENGTH) {
                    words[numWords].word[j] = toupper(line[i + j]);
                    j++;
                }
                words[numWords].word[j] = '\0';
                words[numWords].count = 1;
                numWords++;
            }
            i++;
        }
    }

    fclose(file);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}