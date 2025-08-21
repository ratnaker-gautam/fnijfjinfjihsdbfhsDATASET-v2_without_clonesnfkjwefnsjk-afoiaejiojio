//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define SIZE 3
#define X 'X'
#define O 'O'
#define BLANK ' '

int board[SIZE][SIZE];

void init_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      board[i][j] = BLANK;
    }
  }
}

void print_board() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

int check_win(char player) {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < SIZE; j++) {
    if (board[0][j] == player && board[1][j] == player && board[2][j] == player) {
      return 1;
    }
  }

  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  }
  if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  }

  return 0;
}

int minimax(int depth, char player) {
  // Check if the game is over
  int winner = check_win(X);
  if (winner) {
    return -1;
  }
  winner = check_win(O);
  if (winner) {
    return 1;
  }
  if (depth == 0) {
    return 0;
  }

  // Get all possible moves
  int moves[SIZE * SIZE];
  int num_moves = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == BLANK) {
        moves[num_moves++] = i * SIZE + j;
      }
    }
  }

  // Evaluate each move
  int best_score = -2;
  int best_move = -1;
  for (int i = 0; i < num_moves; i++) {
    int move = moves[i];
    int row = move / SIZE;
    int col = move % SIZE;
    board[row][col] = player;
    int score = -minimax(depth - 1, player == X ? O : X);
    board[row][col] = BLANK;
    if (score > best_score) {
      best_score = score;
      best_move = move;
    }
  }

  return best_score;
}

int get_best_move() {
  int best_score = -2;
  int best_move = -1;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (board[i][j] == BLANK) {
        board[i][j] = X;
        int score = -minimax(2, O);
        board[i][j] = BLANK;
        if (score > best_score) {
          best_score = score;
          best_move = i * SIZE + j;
        }
      }
    }
  }
  return best_move;
}

int main() {
  init_board();
  print_board();

  while (1) {
    // Get the player's move
    int row, col;
    printf("Enter your move (row, col): ");
    scanf("%d %d", &row, &col);

    // Check if the move is valid
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || board[row][col] != BLANK) {
      printf("Invalid move. Try again.\n");
      continue;
    }

    // Place the player's move on the board
    board[row][col] = X;

    // Print the updated board
    print_board();

    // Check if the player has won
    int winner = check_win(X);
    if (winner) {
      printf("You win!\n");
      break;
    }

    // Get the AI's move
    int best_move = get_best_move();
    row = best_move / SIZE;
    col = best_move % SIZE;

    // Place the AI's move on the board
    board[row][col] = O;

    // Print the updated board
    print_board();

    // Check if the AI has won
    winner = check_win(O);
    if (winner) {
      printf("The AI wins!\n");
      break;
    }

    // Check if the game is a draw
    int draw = 1;
    for (int i = 0; i < SIZE; i++) {
      for (int j = 0; j < SIZE; j++) {
        if (board[i][j] == BLANK) {
          draw = 0;
        }
      }
    }
    if (draw) {
      printf("It's a draw!\n");
      break;
    }
  }

  return 0;
}