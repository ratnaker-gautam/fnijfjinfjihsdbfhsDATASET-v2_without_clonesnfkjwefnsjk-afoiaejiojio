//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 5000
#define MAX_WORD_LEN 10

typedef struct {
    char word[MAX_WORD_LEN];
    int length;
} Word;

Word words[MAX_WORDS];
int numWords;

void initWords() {
    FILE *fp = fopen("words.txt", "r");
    char line[MAX_WORD_LEN];
    int i = 0;

    if (fp == NULL) {
        printf("Error: could not open words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        words[i].length = strlen(line);
        strcpy(words[i].word, line);
        i++;
    }

    numWords = i;
    fclose(fp);
}

void shuffleWords() {
    for (int i = 0; i < numWords; i++) {
        int j = rand() % numWords;
        Word temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }
}

void printWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s ", words[i].word);
    }
}

void typeWords() {
    for (int i = 0; i < numWords; i++) {
        printf("%s ", words[i].word);
        fflush(stdout);
        char input[MAX_WORD_LEN];
        scanf("%s", input);
        if (strcmp(input, words[i].word)!= 0) {
            printf("Incorrect!\n");
            return;
        }
    }
    printf("Correct!\n");
}

int main() {
    srand(time(NULL));
    initWords();
    shuffleWords();
    int score = 0;

    for (int i = 0; i < numWords; i++) {
        printf("Word %d: ", i + 1);
        printWords();
        typeWords();
        if (i == numWords - 1) {
            printf("Your final score is: %d\n", score);
        }
    }

    return 0;
}