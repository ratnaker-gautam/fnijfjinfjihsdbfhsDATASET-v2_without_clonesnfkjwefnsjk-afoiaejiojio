//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORD_LENGTH 15
#define NUM_WORDS 10
#define MIN_TYPING_SPEED 40
#define MAX_ATTEMPTS 3

typedef struct {
    char word[WORD_LENGTH + 1];
    int score;
} Word;

Word words[NUM_WORDS];

void initializeWords() {
    for (int i = 0; i < NUM_WORDS; i++) {
        strcpy(words[i].word, "apple"); // Replace with unique words of length WORD_LENGTH
        words[i].score = 0;
    }
}

void printWords() {
    printf("\n-------------------\n");
    printf("| Typing Test |\n");
    printf("-------------------\n");

    for (int i = 0; i < NUM_WORDS; i++) {
        printf("| %2d. %s |\n", i + 1, words[i].word);
    }

    printf("\n-------------------\n");
}

int main() {
    srand(time(NULL));
    Word *currentWord;
    int attempts = 0;

    initializeWords();

    while (attempts < MAX_ATTEMPTS) {
        currentWord = &words[rand() % NUM_WORDS];

        printf("\nType the following word: %s\n", currentWord->word);
        fflush(stdout);

        char userInput[WORD_LENGTH + 1];
        scanf("%s", userInput);
        fflush(stdin);

        int typoCount = 0;
        for (int i = 0; i < strlen(currentWord->word); i++) {
            if (userInput[i] != currentWord->word[i]) {
                typoCount++;
            }
        }

        if (typoCount == 0) {
            printf("Correct!\n");
            currentWord->score += 10;
            break;
        } else {
            printf("Incorrect! You had %d typo(s). Try again.\n", typoCount);
            attempts++;
        }
    }

    if (attempts == MAX_ATTEMPTS) {
        printf("\nYou have reached the maximum number of attempts.\n");
        printf("Your final score is:\n");

        int totalScore = 0;
        for (int i = 0; i < NUM_WORDS; i++) {
            totalScore += words[i].score;
            printf("| %2d. %s | Score: %d\n", i + 1, words[i].word, words[i].score);
        }

        printf("\nYour total score is %d.\n", totalScore);
    }

    return 0;
}