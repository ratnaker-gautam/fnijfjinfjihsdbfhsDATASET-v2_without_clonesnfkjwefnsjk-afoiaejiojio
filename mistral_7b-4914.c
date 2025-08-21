//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LENGTH 100
#define NUM_OF_WORDS 10
#define WORD_LENGTH_MIN 3
#define WORD_LENGTH_MAX 20
#define SECONDS_PER_QUESTION 3

void generateRandomWords(char words[][MAX_STR_LENGTH], int *pNumOfWords);
void printRandomWord(char words[][MAX_STR_LENGTH], int numOfWords);
int isWordCorrect(char word[MAX_STR_LENGTH], char randomWord[MAX_STR_LENGTH]);
void printResult(int secondsElapsed, int numOfCorrectAnswers, int numOfQuestions);

int main() {
    char words[NUM_OF_WORDS][MAX_STR_LENGTH];
    int numOfWords = 0;
    generateRandomWords(words, &numOfWords);

    clock_t start = clock();

    for (int i = 0; i < numOfWords; i++) {
        printRandomWord(words, numOfWords);
        char userInput[MAX_STR_LENGTH];
        scanf("%s", userInput);
        if (isWordCorrect(userInput, words[i])) {
            printf("Correct!\n");
        } else {
            printf("Incorrect, the correct answer was: %s\n", words[i]);
        }
    }

    clock_t end = clock();
    printResult(SECONDS_PER_QUESTION * (end - start) / CLOCKS_PER_SEC, numOfWords, numOfWords);

    return 0;
}

void generateRandomWords(char words[][MAX_STR_LENGTH], int *pNumOfWords) {
    *pNumOfWords = 0;

    for (int i = 0; i < NUM_OF_WORDS; i++) {
        char word[MAX_STR_LENGTH] = {0};
        int length = rand() % (WORD_LENGTH_MAX - WORD_LENGTH_MIN + 1) + WORD_LENGTH_MIN;

        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
            if (j == length - 1 && rand() % 2 == 0) word[j] += rand() % 3 + '0';
        }

        strcpy(words[*pNumOfWords], word);
        (*pNumOfWords)++;
    }
}

void printRandomWord(char words[][MAX_STR_LENGTH], int numOfWords) {
    int randomIndex = rand() % numOfWords;
    printf("Type the following word as fast as you can: %s\n", words[randomIndex]);
}

int isWordCorrect(char word[MAX_STR_LENGTH], char randomWord[MAX_STR_LENGTH]) {
    return strcmp(word, randomWord) == 0;
}

void printResult(int secondsElapsed, int numOfCorrectAnswers, int numOfQuestions) {
    printf("\nYou answered %d out of %d questions correctly within %d seconds.\n", numOfCorrectAnswers, numOfQuestions, secondsElapsed);
}