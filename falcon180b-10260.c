//Falcon-180B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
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

void printWords(FILE* output) {
    int i;
    for (i = 0; i < numWords; i++) {
        fprintf(output, "%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE* input = fopen(argv[1], "r");
    if (input == NULL) {
        printf("Error: Could not open input file\n");
        return 1;
    }

    FILE* output = fopen(argv[2], "w");
    if (output == NULL) {
        printf("Error: Could not open output file\n");
        fclose(input);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, input)!= NULL) {
        char* word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, ",.!?;:");
        }
    }

    printWords(output);

    fclose(input);
    fclose(output);

    return 0;
}