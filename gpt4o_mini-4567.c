//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_ROUNDS 10
#define INPUT_SIZE 10

int sequence[MAX_LENGTH];
int currentRound = 0;
int gameOver = 0;

// Function Declarations
void generateSequence();
void displaySequence();
void getPlayerInput();
int compareSequences();
void showInstructions();

void showInstructions() {
    printf("Welcome to the Memory Game!\n");
    printf("You will be shown a sequence of numbers and you need to memorize it.\n");
    printf("After each round, you'll need to recreate the sequence.\n");
    printf("The length of the sequence increases with each round.\n");
    printf("Type your answer when prompted and press Enter.\n");
    printf("Good luck!\n\n");
}

void generateSequence() {
    for (int i = 0; i <= currentRound; i++) {
        sequence[i] = rand() % 9 + 1; // Random number between 1 and 9
    }
}

void displaySequence() {
    printf("Memorize this sequence:\n");
    for (int i = 0; i <= currentRound; i++) {
        printf("%d ", sequence[i]);
        fflush(stdout); // Ensure output is shown immediately
        usleep(1000 * 1000); // Pause for 1 second
    }
    printf("\n");
    sleep(2); // Hold for a bit before clearing the screen
    printf("\033[H\033[J"); // Clear screen
}

void getPlayerInput() {
    char input[INPUT_SIZE];
    printf("Enter the sequence (space-separated): ");
    fgets(input, INPUT_SIZE, stdin);

    char *token = strtok(input, " ");
    int idx = 0;
    while (token != NULL && idx <= currentRound) {
        if (atoi(token) != sequence[idx]) {
            gameOver = 1; 
            return;
        }
        token = strtok(NULL, " ");
        idx++;
    }
    if (idx != currentRound + 1) {
        gameOver = 1; 
    }
}

int compareSequences() {
    return gameOver == 0;
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    showInstructions();

    while (!gameOver && currentRound < MAX_ROUNDS) {
        generateSequence();
        displaySequence(); // Display the sequence to memorize

        getPlayerInput(); // Get player input
        
        if (compareSequences()) {
            printf("Correct! Moving to round %d...\n", currentRound + 1);
            currentRound++;
            sleep(1);
        } else {
            printf("Incorrect! Game Over! You reached round %d.\n", currentRound + 1);
            gameOver = 1; // Set game over state
        }
    }

    if (currentRound == MAX_ROUNDS) {
        printf("Congratulations! You've completed all rounds!\n");
    }

    return 0;
}