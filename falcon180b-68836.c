//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readWords(FILE* file, char* buffer, WordCount* wordCounts) {
    int i = 0;
    while (fgets(buffer, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(buffer, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                for (int j = 0; j < strlen(word); j++) {
                    if (!isalpha(word[j])) {
                        word[j] = '\0';
                    }
                }
                int index = 0;
                while (index < MAX_WORDS && strcmp(wordCounts[index].word, word)!= 0) {
                    index++;
                }
                if (index == MAX_WORDS) {
                    printf("Too many unique words.\n");
                    exit(1);
                }
                if (strcmp(wordCounts[index].word, word) == 0) {
                    wordCounts[index].count++;
                } else {
                    strcpy(wordCounts[index].word, word);
                    wordCounts[index].count = 1;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void printWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, "")!= 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }
    char buffer[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    readWords(file, buffer, wordCounts);
    printWordCounts(wordCounts);
    fclose(file);
    return 0;
}