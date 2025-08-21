//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: Donald Knuth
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

int main() {
    srand(time(NULL));

    Word words[MAX_WORDS];
    int numWords = 0;

    // Load words from a file
    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error loading words\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int len = strlen(line);
        if (len > 0 && isalpha(line[0])) {
            words[numWords].length = len;
            strcpy(words[numWords].word, line);
            numWords++;
        }
    }

    fclose(fp);

    // Shuffle the words
    for (int i = 0; i < numWords; i++) {
        int j = rand() % numWords;
        Word temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }

    int score = 0;
    int lives = 3;
    int level = 1;

    printf("Welcome to the Word Game!\n");
    printf("Level %d\n", level);

    while (lives > 0) {
        Word word = words[level - 1];
        printf("Guess the word (%d letters): ", word.length);

        char guess[MAX_WORD_LENGTH];
        fgets(guess, MAX_WORD_LENGTH, stdin);
        guess[strcspn(guess, "\n")] = '\0';

        int correct = 0;
        for (int i = 0; i < word.length; i++) {
            if (tolower(guess[i]) == tolower(word.word[i])) {
                correct++;
            }
        }

        if (correct == word.length) {
            printf("Correct!\n");
            score++;
        } else {
            printf("Incorrect.\n");
            lives--;
        }

        if (lives == 0) {
            printf("Game over. Your score is %d.\n", score);
            return 0;
        }

        level++;
    }

    printf("You win! Your score is %d.\n", score);
    return 0;
}