//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char line[MAX_WORD_LEN];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char *word = strtok(line, ",.?!;");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }

            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                printf("Error: Word too long.\n");
                exit(1);
            }

            strcpy(words[numWords].word, word);
            words[numWords].count = 0;
            numWords++;

            word = strtok(NULL, ",.?!;");
        }
    }

    fclose(file);

    for (int i = 0; i < numWords; i++) {
        char *word = words[i].word;
        int len = strlen(word);
        for (int j = 0; j < len; j++) {
            if (isalpha(word[j])) {
                word[j] = tolower(word[j]);
            }
        }

        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}