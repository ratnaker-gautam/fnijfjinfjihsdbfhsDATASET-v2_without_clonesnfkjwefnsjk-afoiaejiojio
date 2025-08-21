//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords;

void loadWords() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *token;
    int i = 0;

    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error loading words file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }
            strcpy(words[i].word, token);
            words[i].length = strlen(token);
            i++;
            token = strtok(NULL, " ");
        }
    }

    numWords = i;
    fclose(file);
}

void printWords() {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    loadWords();
    printWords();

    int wordIndex, correctWords = 0, wrongWords = 0, totalWords = 0;
    float accuracy = 0.0;
    char input[MAX_WORD_LENGTH];
    int inputLength;
    int startTime, endTime;

    srand(time(NULL));
    wordIndex = rand() % numWords;

    startTime = clock();

    while (1) {
        printf("\nType the word '%s': ", words[wordIndex].word);
        fgets(input, MAX_WORD_LENGTH, stdin);
        inputLength = strlen(input);

        if (inputLength > words[wordIndex].length) {
            printf("Error: Input is too long.\n");
            continue;
        }

        if (strcmp(input, words[wordIndex].word) == 0) {
            correctWords++;
        } else {
            wrongWords++;
        }

        totalWords++;
        wordIndex = (wordIndex + 1) % numWords;
    }

    endTime = clock();
    accuracy = ((float)correctWords / totalWords) * 100.0;

    printf("\nYou typed %d words in %.2f seconds with %.2f%% accuracy.\n",
           totalWords, (float)(endTime - startTime) / CLOCKS_PER_SEC, accuracy);

    return 0;
}