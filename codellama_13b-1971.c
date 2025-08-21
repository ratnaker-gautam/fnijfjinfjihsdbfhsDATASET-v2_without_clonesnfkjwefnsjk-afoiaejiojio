//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: accurate
int main() {
  char board[3][3] = {
    {' ', ' ', ' '},
    {' ', ' ', ' '},
    {' ', ' ', ' '}
  };

  int player = 1;
  int computer = 2;
  int turn = 0;

  while (turn < 9) {
    if (player == 1) {
      int row, col;
      printf("Enter row and column (e.g. 2 3): ");
      scanf("%d %d", &row, &col);

      if (board[row][col] == ' ') {
        board[row][col] = 'X';
        player = 2;
        turn++;
      } else {
        printf("Invalid move. Try again.\n");
      }
    } else {
      int row, col;
      row = rand() % 3;
      col = rand() % 3;

      if (board[row][col] == ' ') {
        board[row][col] = 'O';
        computer = 1;
        turn++;
      } else {
        printf("Invalid move. Try again.\n");
      }
    }

    print_board(board);

    if (check_win(board, player)) {
      printf("Player wins!\n");
      break;
    } else if (check_win(board, computer)) {
      printf("Computer wins!\n");
      break;
    } else if (turn == 9) {
      printf("It's a tie!\n");
      break;
    }
  }

  return 0;
}

void print_board(char board[3][3]) {
  printf("\n");
  printf("  %c | %c | %c\n", board[0][0], board[0][1], board[0][2]);
  printf("  ----------\n");
  printf("  %c | %c | %c\n", board[1][0], board[1][1], board[1][2]);
  printf("  ----------\n");
  printf("  %c | %c | %c\n", board[2][0], board[2][1], board[2][2]);
  printf("\n");
}

int check_win(char board[3][3], int player) {
  if (board[0][0] == player && board[0][1] == player && board[0][2] == player) {
    return 1;
  } else if (board[1][0] == player && board[1][1] == player && board[1][2] == player) {
    return 1;
  } else if (board[2][0] == player && board[2][1] == player && board[2][2] == player) {
    return 1;
  } else if (board[0][0] == player && board[1][0] == player && board[2][0] == player) {
    return 1;
  } else if (board[0][1] == player && board[1][1] == player && board[2][1] == player) {
    return 1;
  } else if (board[0][2] == player && board[1][2] == player && board[2][2] == player) {
    return 1;
  } else if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return 1;
  } else if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return 1;
  } else {
    return 0;
  }
}