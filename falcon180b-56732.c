//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void initWords(Word* words) {
    memset(words, 0, sizeof(Word) * MAX_WORDS);
}

int compareWords(const void* a, const void* b) {
    const Word* wordA = a;
    const Word* wordB = b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

void countWords(char* text, Word* words) {
    char* word = strtok(text, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_LENGTH; i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        int index = 0;
        while (index < MAX_WORDS && words[index].count > 0) {
            if (strcmp(words[index].word, word) == 0) {
                words[index].count++;
                break;
            }
            index++;
        }
        if (index == MAX_WORDS) {
            printf("Error: Too many unique words.\n");
            exit(1);
        } else if (index == 0) {
            strcpy(words[index].word, word);
            words[index].count = 1;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void printWords(Word* words) {
    qsort(words, MAX_WORDS, sizeof(Word), compareWords);
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char text[1000000];
    fread(text, 1, sizeof(text), file);
    fclose(file);

    Word words[MAX_WORDS];
    initWords(words);

    countWords(text, words);

    printWords(words);

    return 0;
}