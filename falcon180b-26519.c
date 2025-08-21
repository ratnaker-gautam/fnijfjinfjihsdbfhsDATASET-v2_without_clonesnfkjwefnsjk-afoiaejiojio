//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} WordTranslation;

int readWords(char *filename, WordTranslation *words) {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int count = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return 0;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        strcpy(words[count].word, line);
        count++;
    }

    fclose(file);
    return count;
}

int translateWords(WordTranslation *words, int count) {
    int i;
    for (i = 0; i < count; i++) {
        printf("%s -> %s\n", words[i].word, words[i].translation);
    }
}

int main() {
    WordTranslation words[MAX_WORDS];
    int count;

    count = readWords("words.txt", words);
    if (count == 0) {
        return 1;
    }

    translateWords(words, count);

    return 0;
}