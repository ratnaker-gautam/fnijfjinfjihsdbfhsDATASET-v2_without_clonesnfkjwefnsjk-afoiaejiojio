//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 30

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords = 0;

void addWord(char *word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords() {
    int i;
    for (i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char **argv) {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LEN];
    int i, j, k;

    if (argc < 2) {
        printf("Usage: spellcheck <filename>\n");
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        i = 0;
        while ((j = strcspn(line + i, ",.!?;:\"'"))!= strlen(line)) {
            k = 0;
            while (k < j && line[i + k]!= '\'') {
                if (line[i + k] == '-') {
                    k++;
                }
                word[k] = line[i + k];
                k++;
            }
            word[k] = '\0';
            addWord(word);
            i += j;
        }
    }

    fclose(file);

    printWords();

    return 0;
}