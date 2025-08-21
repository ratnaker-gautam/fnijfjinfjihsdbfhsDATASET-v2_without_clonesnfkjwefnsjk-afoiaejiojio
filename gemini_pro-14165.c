//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// the board
char board[3][3];

// the player
char player = 'X';

// the computer
char computer = 'O';

// the winner
char winner = ' ';

// function to print the board
void print_board() {
  printf("\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf(" %c ", board[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

// function to check if the game is over
int game_over() {
  // check if there is a winner
  for (int i = 0; i < 3; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      winner = board[i][0];
      return 1;
    }
    if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ') {
      winner = board[0][i];
      return 1;
    }
  }
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    winner = board[0][0];
    return 1;
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    winner = board[0][2];
    return 1;
  }

  // check if there is a tie
  int count = 0;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] != ' ') {
        count++;
      }
    }
  }
  if (count == 9) {
    winner = 'T';
    return 1;
  }

  // the game is not over yet
  return 0;
}

// function to get the computer's move
void computer_move() {
  // check if the computer can win
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = computer;
        if (game_over()) {
          board[i][j] = ' ';
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // check if the player can win
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = player;
        if (game_over()) {
          board[i][j] = computer;
          return;
        }
        board[i][j] = ' ';
      }
    }
  }

  // play randomly
  srand(time(NULL));
  int i = rand() % 3;
  int j = rand() % 3;
  while (board[i][j] != ' ') {
    i = rand() % 3;
    j = rand() % 3;
  }
  board[i][j] = computer;
}

// function to get the player's move
void player_move() {
  int i, j;
  printf("Enter your move (row, column): ");
  scanf("%d %d", &i, &j);
  while (board[i - 1][j - 1] != ' ') {
    printf("Invalid move. Try again: ");
    scanf("%d %d", &i, &j);
  }
  board[i - 1][j - 1] = player;
}

// main function
int main() {
  // initialize the board
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }

  // print the board
  print_board();

  // game loop
  while (!game_over()) {
    // player move
    player_move();
    print_board();

    // computer move
    computer_move();
    print_board();
  }

  // print the winner
  if (winner == 'X') {
    printf("Player wins!\n");
  } else if (winner == 'O') {
    printf("Computer wins!\n");
  } else {
    printf("Tie!\n");
  }

  return 0;
}