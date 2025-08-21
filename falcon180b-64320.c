//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_FILE_SIZE 1000000

struct WordCount {
    char word[MAX_WORD_SIZE];
    int count;
};

void readWords(FILE *file, struct WordCount *words) {
    char line[MAX_FILE_SIZE];
    char *word;
    int i = 0;

    while (fgets(line, MAX_FILE_SIZE, file)!= NULL) {
        word = strtok(line, " \t\n\r\f\v");
        while (word!= NULL) {
            if (i >= MAX_WORD_SIZE) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strcpy(words[i].word, word);
            words[i].count++;
            i++;
            word = strtok(NULL, " \t\n\r\f\v");
        }
    }
}

void printWords(int numWords, struct WordCount *words) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct WordCount words[MAX_FILE_SIZE / MAX_WORD_SIZE];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    readWords(file, words);
    fclose(file);

    numWords = sizeof(words) / sizeof(words[0]);
    printWords(numWords, words);

    return 0;
}