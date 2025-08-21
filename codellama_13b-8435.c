//Code Llama-13B DATASET v1.0 Category: Terminal Based Game ; Style: paranoid
// Paranoid Game
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

// Function Prototypes
void clearScreen();
void printInstructions();
void printGameOver();
void playGame();
int getUserInput();
int checkAnswer();

// Global Variables
int answer;
int score = 0;
int lives = 3;

int main() {
  // Set random answer
  srand(time(0));
  answer = rand() % 100 + 1;

  // Print instructions
  printInstructions();

  // Play game
  playGame();

  // Print game over message
  printGameOver();

  return 0;
}

// Functions
void clearScreen() {
  system("cls");
}

void printInstructions() {
  printf("Welcome to the Paranoid Game\n");
  printf("You have 3 lives. You must guess the number between 1 and 100.\n");
  printf("Type 'exit' to quit the game at any time.\n");
  printf("\n");
}

void printGameOver() {
  printf("Game Over\n");
  printf("Your score is %d\n", score);
  printf("Thanks for playing!\n");
}

void playGame() {
  int userInput;
  while (lives > 0) {
    // Get user input
    userInput = getUserInput();

    // Check answer
    if (checkAnswer(userInput)) {
      // Correct answer
      printf("Correct! You guessed the number in %d tries.\n", score);
      printf("You have %d lives left.\n", lives);
      printf("\n");
    } else {
      // Incorrect answer
      printf("Incorrect. The number was %d.\n", answer);
      printf("You have %d lives left.\n", lives);
      printf("\n");
      lives--;
    }

    // Check if game is over
    if (lives == 0) {
      break;
    }

    // Update score
    score++;
  }
}

int getUserInput() {
  int userInput;
  char input[100];

  // Get user input
  printf("Guess a number between 1 and 100: ");
  fgets(input, 100, stdin);
  userInput = atoi(input);

  // Check if user wants to exit
  if (strcmp(input, "exit") == 0) {
    exit(0);
  }

  return userInput;
}

int checkAnswer(int userInput) {
  if (userInput == answer) {
    return 1;
  } else {
    return 0;
  }
}