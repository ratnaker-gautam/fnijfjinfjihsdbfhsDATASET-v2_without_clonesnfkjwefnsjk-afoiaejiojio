//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int numWords = 0;
    int i;
    WordCount words[MAX_NUM_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int j = 0;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL && j < MAX_NUM_WORDS) {
            int len = strlen(token);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            strncpy(words[j].word, token, len);
            words[j].word[len] = '\0';
            words[j].count = 1;
            j++;
            token = strtok(NULL, ",.?!;:");
        }
        numWords += j;
    }

    fclose(file);

    printf("Total number of words: %d\n", numWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}