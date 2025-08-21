//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char **argv) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strcpy(word, "");
                while (isalpha(line[i])) {
                    strcat(word, tolower(line[i]));
                    i++;
                }
                if (strlen(word) > 0) {
                    numWords++;
                    if (numWords > MAX_WORDS) {
                        printf("Maximum number of words exceeded\n");
                        exit(1);
                    }
                    strcpy(words[numWords-1].word, word);
                    words[numWords-1].count = 1;
                }
            }
        }
    }

    fclose(file);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}