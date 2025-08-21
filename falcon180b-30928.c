//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 15
#define MAX_CONSPIRACY_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void readWords(FILE *file, Word *words) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        int j = 0;
        while (line[i]!= '\n' && line[i]!= '\r' && j < MAX_WORD_LENGTH - 1) {
            words[i].word[j] = tolower(line[i]);
            i++;
            j++;
        }
        words[i].word[j] = '\0';
        words[i].count = 0;
        i++;
    }
}

void generateConspiracy(char *conspiracy, int length, Word *words) {
    conspiracy[0] = '\0';
    int i = 0;
    while (i < length) {
        int wordIndex = rand() % MAX_WORDS;
        strcat(conspiracy, words[wordIndex].word);
        i += strlen(words[wordIndex].word) + 1;
        if (i >= length) {
            break;
        }
        if (rand() % 2 == 0) {
            strcat(conspiracy, " ");
            i++;
        }
    }
}

int main() {
    FILE *file;
    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }
    Word words[MAX_WORDS];
    readWords(file, words);
    fclose(file);

    srand(time(NULL));

    char conspiracy[MAX_CONSPIRACY_LENGTH];
    int length = rand() % MAX_CONSPIRACY_LENGTH + 10;
    generateConspiracy(conspiracy, length, words);

    printf("Random Conspiracy Theory:\n%s\n", conspiracy);

    return 0;
}