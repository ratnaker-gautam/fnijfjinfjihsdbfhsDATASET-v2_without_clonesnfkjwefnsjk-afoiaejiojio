//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[100];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many words in input file.\n");
                return 1;
            }
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Enter a word to translate:\n");
    scanf("%s", words[0].word);

    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, words[0].word) == 0) {
            printf("Alien language translation of \"%s\": %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}