//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: systematic
/*
 * Trivia table game in C
 * 
 * By Darry101
 * 
 * This game is a simple trivia game that tests the player's knowledge on a variety of topics.
 * The game is played by rolling a die to determine the category of the question, and then answering the question.
 * If the player answers the question correctly, they move up one space on the game board.
 * If the player answers the question incorrectly, they move down one space.
 * The game ends when the player reaches the finish line.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the game board
char game_board[10][10] = {
  {'S', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', 'F'},
  {'1', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'2', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'3', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'4', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'5', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'6', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'7', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'8', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
  {'9', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
};

// Define the trivia questions
char trivia_questions[10][100] = {
  {"What is the capital of France?"},
  {"Who was the first president of the United States?"},
  {"What is the largest mammal on Earth?"},
  {"What is the name of the highest mountain in the world?"},
  {"What is the name of the largest ocean in the world?"},
  {"What is the name of the most populous country in the world?"},
  {"What is the name of the currency used in the United Kingdom?"},
  {"What is the name of the largest city in the world?"},
  {"What is the name of the most popular sport in the world?"},
  {"What is the name of the most visited tourist attraction in the world?"},
};

// Define the trivia answers
char trivia_answers[10][100] = {
  {"Paris"},
  {"George Washington"},
  {"Blue whale"},
  {"Mount Everest"},
  {"Pacific Ocean"},
  {"China"},
  {"Pound sterling"},
  {"Tokyo"},
  {"Soccer"},
  {"The Great Wall of China"},
};

// Define the game state
int player_position = 1;
int roll_count = 0;

// Main game loop
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Print the game board
  print_game_board();

  // Main game loop
  while (player_position != 10) {
    // Roll the die
    int roll = rand() % 6 + 1;
    roll_count++;

    // Print the roll
    printf("You rolled a %d.\n", roll);

    // Move the player
    player_position += roll;

    // Check if the player has reached the finish line
    if (player_position == 10) {
      printf("Congratulations! You have reached the finish line.\n");
      break;
    }

    // Ask the player a trivia question
    int question_index = rand() % 10;
    printf("Question %d: %s\n", question_index + 1, trivia_questions[question_index]);

    // Get the player's answer
    char answer[100];
    scanf("%s", answer);

    // Check if the player's answer is correct
    if (strcmp(answer, trivia_answers[question_index]) == 0) {
      printf("Correct!\n");
      player_position++;
    } else {
      printf("Incorrect.\n");
      player_position--;
    }

    // Print the game board
    print_game_board();
  }

  // Print the final score
  printf("Final score: %d rolls.\n", roll_count);

  return 0;
}

// Function to print the game board
void print_game_board() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%c ", game_board[i][j]);
    }
    printf("\n");
  }
}