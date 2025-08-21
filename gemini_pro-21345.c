//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE];
int player_turn;

void initialize_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

void print_board() {
  printf("   |   |   \n");
  for (int i = 0; i < BOARD_SIZE; i++) {
    printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
    printf("   |   |   \n");
  }
}

int check_winner() {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ') {
      return board[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ') {
      return board[0][j];
    }
  }

  // Check diagonals
  if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ') {
    return board[0][0];
  }
  if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ') {
    return board[0][2];
  }

  // Check for a tie
  int tie = 1;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        tie = 0;
        break;
      }
    }
  }
  if (tie) {
    return 'T';
  }

  // No winner yet
  return ' ';
}

int ai_move() {
  // Check if there is a winning move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'O';
        if (check_winner() == 'O') {
          return 0;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Check if there is a blocking move
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        board[i][j] = 'X';
        if (check_winner() == 'X') {
          board[i][j] = 'O';
          return 0;
        }
        board[i][j] = ' ';
      }
    }
  }

  // Choose a random empty square
  while (1) {
    int i = rand() % BOARD_SIZE;
    int j = rand() % BOARD_SIZE;
    if (board[i][j] == ' ') {
      board[i][j] = 'O';
      return 0;
    }
  }
}

int main() {
  initialize_board();
  print_board();

  while (1) {
    // Get player input
    int x, y;
    printf("Enter your move (row, column): ");
    scanf("%d %d", &x, &y);

    // Check if the move is valid
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE || board[x][y] != ' ') {
      printf("Invalid move. Please try again.\n");
      continue;
    }

    // Place the player's move
    board[x][y] = 'X';

    // Print the updated board
    print_board();

    // Check if the player has won
    int winner = check_winner();
    if (winner == 'X') {
      printf("You win!\n");
      break;
    } else if (winner == 'O') {
      printf("The AI wins!\n");
      break;
    } else if (winner == 'T') {
      printf("Tie game!\n");
      break;
    }

    // Get the AI's move
    ai_move();

    // Print the updated board
    print_board();

    // Check if the AI has won
    winner = check_winner();
    if (winner == 'X') {
      printf("You win!\n");
      break;
    } else if (winner == 'O') {
      printf("The AI wins!\n");
      break;
    } else if (winner == 'T') {
      printf("Tie game!\n");
      break;
    }
  }

  return 0;
}