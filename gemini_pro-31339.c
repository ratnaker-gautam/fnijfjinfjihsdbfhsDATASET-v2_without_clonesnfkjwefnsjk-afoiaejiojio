//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: dynamic
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define X  1
#define O -1

#define TOP_LEFT 0
#define TOP_MID 1
#define TOP_RIGHT 2
#define MID_LEFT 3
#define CENTER 4
#define MID_RIGHT 5
#define BOT_LEFT 6
#define BOT_MID 7
#define BOT_RIGHT 8

int board[9];
int scores[9];
int best_move = -1;
int state = 0;

void clear_board() {
  for (int i = 0; i < 9; i++) {
    board[i] = 0;
    scores[i] = 0;
  }
  best_move = -1;
  state = 0;
}

void print_board() {
  for (int i = 0; i < 9; i += 3) {
    for (int j = 0; j < 3; j++) {
      if (board[i + j] == X) {
        printf("X");
      } else if (board[i + j] == O) {
        printf("O");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int check_winner() {
  int win = 0;
  if ((win = board[TOP_LEFT] + board[TOP_MID] + board[TOP_RIGHT]) == 3 ||
      (win = board[MID_LEFT] + board[CENTER] + board[MID_RIGHT]) == 3 ||
      (win = board[BOT_LEFT] + board[BOT_MID] + board[BOT_RIGHT]) == 3 ||
      (win = board[TOP_LEFT] + board[MID_LEFT] + board[BOT_LEFT]) == 3 ||
      (win = board[TOP_MID] + board[CENTER] + board[BOT_MID]) == 3 ||
      (win = board[TOP_RIGHT] + board[MID_RIGHT] + board[BOT_RIGHT]) == 3 ||
      (win = board[TOP_LEFT] + board[CENTER] + board[BOT_RIGHT]) == 3 ||
      (win = board[TOP_RIGHT] + board[CENTER] + board[BOT_LEFT]) == 3) {
    state = X;
  } else if ((win = board[TOP_LEFT] + board[TOP_MID] + board[TOP_RIGHT]) == -3 ||
      (win = board[MID_LEFT] + board[CENTER] + board[MID_RIGHT]) == -3 ||
      (win = board[BOT_LEFT] + board[BOT_MID] + board[BOT_RIGHT]) == -3 ||
      (win = board[TOP_LEFT] + board[MID_LEFT] + board[BOT_LEFT]) == -3 ||
      (win = board[TOP_MID] + board[CENTER] + board[BOT_MID]) == -3 ||
      (win = board[TOP_RIGHT] + board[MID_RIGHT] + board[BOT_RIGHT]) == -3 ||
      (win = board[TOP_LEFT] + board[CENTER] + board[BOT_RIGHT]) == -3 ||
      (win = board[TOP_RIGHT] + board[CENTER] + board[BOT_LEFT]) == -3) {
    state = O;
  } else if (win == 0) {
    state = 0;
  }
  return state;
}

int computer_move() {
  int best_score = -1000;
  for (int i = 0; i < 9; i++) {
    if (board[i] == 0) {
      board[i] = X;
      scores[i] = minimax(O, i);
      if (scores[i] > best_score) {
        best_score = scores[i];
        best_move = i;
      }
      board[i] = 0;
    }
  }
  return best_move;
}

int minimax(int player, int move) {
  int score = check_winner();
  if (score != 0) {
    return score * player;
  }
  int best_score = -1000;
  for (int i = 0; i < 9; i++) {
    if (board[i] == 0) {
      board[i] = player;
      scores[i] = minimax(-player, i);
      if (scores[i] > best_score) {
        best_score = scores[i];
      }
      board[i] = 0;
    }
  }
  return best_score;
}

int main() {
  clear_board();
  print_board();
  while (state == 0) {
    int move = computer_move();
    board[move] = X;
    print_board();
    if (check_winner() != 0) {
      break;
    }
    printf("Enter your move (1-9): ");
    int player_move;
    scanf("%d", &player_move);
    player_move--;
    if (player_move < 0 || player_move > 8 || board[player_move] != 0) {
      printf("Invalid move. Try again.\n");
      continue;
    }
    board[player_move] = O;
    print_board();
  }
  if (state == X) {
    printf("You lose!\n");
  } else if (state == O) {
    printf("You win!\n");
  } else {
    printf("Tie!\n");
  }
  return 0;
}