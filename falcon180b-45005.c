//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LEN];
    char *word;
    char *delimiters = ",.?!;:\"'()[]{}<>";
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read input file and count words
    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, delimiters);
        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, delimiters);
        }
    }

    // Print word counts
    printf("Word counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(file);

    return 0;
}