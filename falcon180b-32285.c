//Falcon-180B DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void ReadFile(FILE* file, Word words[MAX_WORDS]) {
    char line[1000];
    char* word = NULL;
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            strcpy(words[i].word, word);
            words[i].count = 1;
            i++;

            word = strtok(NULL, ",.?!;:");
        }
    }
}

void CountWords(Word words[MAX_WORDS]) {
    int i = 0;

    while (i < MAX_WORDS) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
        i++;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Error: Filename not specified.\n");
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    Word words[MAX_WORDS];
    ReadFile(file, words);
    fclose(file);

    CountWords(words);

    return 0;
}