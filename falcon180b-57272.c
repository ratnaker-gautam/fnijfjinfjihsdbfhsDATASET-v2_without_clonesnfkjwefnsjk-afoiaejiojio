//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include<stdio.h>
#include<ctype.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>

#define MAX_WORD_SIZE 100
#define ALPHABET_SIZE 26
#define MAX_LINE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFrequency;

void initializeFrequency(WordFrequency *wordFrequency) {
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        wordFrequency[i].frequency = 0;
    }
}

bool isAlphabet(char c) {
    if (c >= 'a' && c <= 'z') {
        return true;
    } else {
        return false;
    }
}

void updateFrequency(WordFrequency *wordFrequency, char c) {
    if (isAlphabet(c)) {
        if (c >= 'a' && c <= 'z') {
            wordFrequency[(int)c - (int)'a'].frequency++;
        }
    }
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    WordFrequency wordFrequency[ALPHABET_SIZE];
    initializeFrequency(wordFrequency);

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        int lineLength = strlen(line);
        for (int i = 0; i < lineLength; i++) {
            char c = line[i];
            if (isAlphabet(c)) {
                updateFrequency(wordFrequency, c);
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (wordFrequency[i].frequency > 0) {
            printf("%c\t%d\n", (char)i + 'a', wordFrequency[i].frequency);
        }
    }

    return 0;
}