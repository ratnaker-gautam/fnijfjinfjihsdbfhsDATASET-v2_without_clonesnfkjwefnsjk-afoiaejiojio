//GPT-4o-mini DATASET v1.0 Category: Periodic Table Quiz ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_QUESTIONS 10

typedef struct {
    char symbol[3];
    char name[20];
    int atomic_number;
} Element;

Element periodicTable[] = {
    {"H", "Hydrogen", 1},
    {"He", "Helium", 2},
    {"Li", "Lithium", 3},
    {"Be", "Beryllium", 4},
    {"B", "Boron", 5},
    {"C", "Carbon", 6},
    {"N", "Nitrogen", 7},
    {"O", "Oxygen", 8},
    {"F", "Fluorine", 9},
    {"Ne", "Neon", 10},
    // Add more elements as needed
};

int total_elements = sizeof(periodicTable) / sizeof(periodicTable[0]);

void displayRules() {
    printf("Welcome to the Periodic Table Quiz!\n");
    printf("Instructions:\n");
    printf("1. Players will take turns answering questions regarding the periodic table.\n");
    printf("2. Each player has 15 seconds to answer each question.\n");
    printf("3. Correct answer awards 1 point. No points for wrong answers.\n");
    printf("4. The player with the most points after 10 questions wins!\n");
    printf("\nLet's begin!\n\n");
}

void askQuestion(int playerNum, int elementIndex) {
    printf("Player %d, what is the name of the element with the symbol '%s'?\n", playerNum, periodicTable[elementIndex].symbol);
}

void getAnswer(int playerNum, int elementIndex, int *score, time_t start) {
    char answer[20];
    time_t end;

    printf("Your answer: ");
    fflush(stdout); // Make sure prompt is displayed before taking input
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove trailing newline

    end = time(NULL);
    if (difftime(end, start) > 15) {
        printf("Time is up! Player %d did not answer in time.\n", playerNum);
        return;
    }

    if (strcasecmp(answer, periodicTable[elementIndex].name) == 0) {
        printf("Correct!\n");
        (*score)++;
    } else {
        printf("Incorrect! The correct answer was '%s'.\n", periodicTable[elementIndex].name);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int scores[MAX_PLAYERS] = {0};
    int currentPlayer = 0;
    int questionsAsked = 0;

    displayRules();

    while (questionsAsked < MAX_QUESTIONS) {
        int elementIndex = rand() % total_elements;
        askQuestion(currentPlayer + 1, elementIndex);
        
        time_t startTime = time(NULL);
        getAnswer(currentPlayer + 1, elementIndex, &scores[currentPlayer], startTime);

        currentPlayer = (currentPlayer + 1) % MAX_PLAYERS;
        questionsAsked++;
    }

    printf("Game Over! Final Scores:\n");
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        printf("Player %d: %d points\n", i + 1, scores[i]);
    }

    int maxScore = 0;
    int winner = -1;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (scores[i] > maxScore) {
            maxScore = scores[i];
            winner = i;
        }
    }

    if (winner != -1) {
        printf("Congratulations Player %d, you are the winner!\n", winner + 1);
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}