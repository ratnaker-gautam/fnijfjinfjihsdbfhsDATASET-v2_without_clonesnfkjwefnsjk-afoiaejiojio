//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int board[3][3];
  int turn;
} tic_tac_toe;

int check_win(tic_tac_toe game) {
  int i, j, k;
  
  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      if (game.board[i][j] == game.turn) {
        for (k = 0; k < 3; k++) {
          if (game.board[i][k] == game.board[j][k] && game.board[i][k] == game.turn) {
            return 1;
          }
        }
      }
    }
  }

  if (game.board[2][2] == game.turn) {
    return 1;
  }

  return 0;
}

int get_player_move(tic_tac_toe game, char* moves) {
  int i, j;
  char move;
  char moves_array[9] = {'1','2','3','A','B','C','D','E','F'};
  
  for (i = 0; i < 9; i++) {
    move = moves_array[i];
    
    if (move!= 'X' && move!= 'O') {
      game.board[i/3][i%3] = game.turn;
      if (check_win(game)) {
        return 1;
      } else if (i == 8) {
        game.turn =!game.turn;
        return 0;
      } else {
        game.board[i/3][i%3] = 0;
      }
    }
  }

  return 0;
}

int main() {
  srand(time(NULL));
  tic_tac_toe game;
  char moves[9] = {'1','2','3','A','B','C','D','E','F'};
  
  game.board[0][0] = 0;
  game.board[0][1] = 0;
  game.board[0][2] = 0;
  
  game.board[1][0] = 0;
  game.board[1][1] = 0;
  game.board[1][2] = 0;
  
  game.board[2][0] = 0;
  game.board[2][1] = 0;
  game.board[2][2] = 0;
  
  game.turn = 'X';
  
  while (!check_win(game)) {
    get_player_move(game, moves);
    printf("Player %c's move: ", (game.turn == 'X'? 'O' : 'X'));
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 3; j++) {
        if (game.board[i][j]!= 0) {
          printf("%c ", game.board[i][j]);
        }
      }
      printf("\n");
    }
    printf(" \n");
    if (game.turn == 'X') {
      game.turn = 'O';
    } else {
      game.turn = 'X';
    }
  }

  if (check_win(game)) {
    printf("Game over. Player %c wins!\n", (game.turn == 'X'? 'O' : 'X'));
  } else {
    printf("Game over. It's a draw!\n");
  }
  
  return 0;
}