//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

// function to generate a random number between 1 and 6
int roll_die() {
  return 1 + rand() % 6;
}

// function to print the current state of the board
void print_board(int board[SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    printf("%d ", board[i]);
  }
  printf("\n");
}

// function to move a player around the board
void move_player(int board[SIZE], int player, int spaces) {
  // move the player forward the specified number of spaces
  board[player] = (board[player] + spaces) % SIZE;

  // if the player lands on a space that is already occupied, they move back to their previous space
  if (board[player] == board[(player + 1) % SIZE]) {
    board[player] = (board[player] - 1 + SIZE) % SIZE;
  }
}

// function to check if a player has won
int check_winner(int board[SIZE]) {
  // check if any player has reached the end of the board
  for (int i = 0; i < SIZE; i++) {
    if (board[i] == SIZE - 1) {
      return i;
    }
  }

  // if no player has won, return -1
  return -1;
}

int main() {
  // initialize the random number generator
  srand(time(NULL));

  // create the game board
  int board[SIZE];
  for (int i = 0; i < SIZE; i++) {
    board[i] = 0;
  }

  // create the players
  int players[2];
  players[0] = 0;
  players[1] = 0;

  // game loop
  while (1) {
    // print the current state of the board
    print_board(board);

    // get the current player's roll
    int roll = roll_die();

    // move the current player
    move_player(board, players[0], roll);

    // check if the current player has won
    int winner = check_winner(board);
    if (winner != -1) {
      printf("Player %d wins!\n", winner + 1);
      break;
    }

    // switch to the next player
    players[0] = (players[0] + 1) % 2;
  }

  return 0;
}