//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// Define the table size
#define TABLE_SIZE 10

// Define the player types
#define PLAYER_ONE 'X'
#define PLAYER_TWO 'O'

// Define the game states
#define GAME_IN_PROGRESS 0
#define PLAYER_ONE_WINS 1
#define PLAYER_TWO_WINS 2
#define DRAW 3

// Create the game table
char table[TABLE_SIZE][TABLE_SIZE];

// Create the game state variable
int game_state = GAME_IN_PROGRESS;

// Function to print the game table
void print_table() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      printf("%c ", table[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a player has won
int check_win(char player) {
  // Check for horizontal wins
  for (int i = 0; i < TABLE_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (table[i][j] == player) {
        count++;
      }
    }
    if (count == TABLE_SIZE) {
      return player == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
    }
  }

  // Check for vertical wins
  for (int j = 0; j < TABLE_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < TABLE_SIZE; i++) {
      if (table[i][j] == player) {
        count++;
      }
    }
    if (count == TABLE_SIZE) {
      return player == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
    }
  }

  // Check for diagonal wins
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < TABLE_SIZE; i++) {
    if (table[i][i] == player) {
      count1++;
    }
    if (table[i][TABLE_SIZE - 1 - i] == player) {
      count2++;
    }
  }
  if (count1 == TABLE_SIZE || count2 == TABLE_SIZE) {
    return player == PLAYER_ONE ? PLAYER_ONE_WINS : PLAYER_TWO_WINS;
  }

  // No wins yet
  return GAME_IN_PROGRESS;
}

// Function to check if the game is a draw
int check_draw() {
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      if (table[i][j] == ' ') {
        return 0;
      }
    }
  }
  return 1;
}

int main() {
  // Initialize the game table
  for (int i = 0; i < TABLE_SIZE; i++) {
    for (int j = 0; j < TABLE_SIZE; j++) {
      table[i][j] = ' ';
    }
  }

  // Get the player names
  char player_one_name[20];
  char player_two_name[20];
  printf("Enter the name of Player One: ");
  scanf("%s", player_one_name);
  printf("Enter the name of Player Two: ");
  scanf("%s", player_two_name);

  // Start the game loop
  while (game_state == GAME_IN_PROGRESS) {
    // Get the move from Player One
    int player_one_move_x;
    int player_one_move_y;
    printf("%s, enter your move (x, y): ", player_one_name);
    scanf("%d %d", &player_one_move_x, &player_one_move_y);

    // Check if the move is valid
    if (player_one_move_x < 0 || player_one_move_x >= TABLE_SIZE || player_one_move_y < 0 || player_one_move_y >= TABLE_SIZE || table[player_one_move_x][player_one_move_y] != ' ') {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    // Place the move on the table
    table[player_one_move_x][player_one_move_y] = PLAYER_ONE;

    // Check if Player One has won
    game_state = check_win(PLAYER_ONE);

    // If Player One has not won, get the move from Player Two
    if (game_state == GAME_IN_PROGRESS) {
      int player_two_move_x;
      int player_two_move_y;
      printf("%s, enter your move (x, y): ", player_two_name);
      scanf("%d %d", &player_two_move_x, &player_two_move_y);

      // Check if the move is valid
      if (player_two_move_x < 0 || player_two_move_x >= TABLE_SIZE || player_two_move_y < 0 || player_two_move_y >= TABLE_SIZE || table[player_two_move_x][player_two_move_y] != ' ') {
        printf("Invalid move. Please try again.\n");
        continue;
      }

      // Place the move on the table
      table[player_two_move_x][player_two_move_y] = PLAYER_TWO;

      // Check if Player Two has won
      game_state = check_win(PLAYER_TWO);
    }

    // Check if the game is a draw
    if (game_state == GAME_IN_PROGRESS) {
      game_state = check_draw();
    }
  }

  // Print the game table
  print_table();

  // Announce the winner
  if (game_state == PLAYER_ONE_WINS) {
    printf("%s wins!\n", player_one_name);
  } else if (game_state == PLAYER_TWO_WINS) {
    printf("%s wins!\n", player_two_name);
  } else {
    printf("Draw!\n");
  }

  return 0;
}