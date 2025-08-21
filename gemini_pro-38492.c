//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct {
  int board[BOARD_SIZE][BOARD_SIZE];
  int player;  // 1 for player 1, -1 for player 2
  int winner;  // 0 for no winner, 1 for player 1, -1 for player 2
} game_state;

void print_board(game_state *game) {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == 1) {
        printf("X");
      } else if (game->board[i][j] == -1) {
        printf("O");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

int check_winner(game_state *game) {
  // Check rows
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (game->board[i][0] != 0 && game->board[i][0] == game->board[i][1] &&
        game->board[i][1] == game->board[i][2]) {
      return game->board[i][0];
    }
  }

  // Check columns
  for (int j = 0; j < BOARD_SIZE; j++) {
    if (game->board[0][j] != 0 && game->board[0][j] == game->board[1][j] &&
        game->board[1][j] == game->board[2][j]) {
      return game->board[0][j];
    }
  }

  // Check diagonals
  if (game->board[0][0] != 0 && game->board[0][0] == game->board[1][1] &&
      game->board[1][1] == game->board[2][2]) {
    return game->board[0][0];
  }
  if (game->board[0][2] != 0 && game->board[0][2] == game->board[1][1] &&
      game->board[1][1] == game->board[2][0]) {
    return game->board[0][2];
  }

  return 0;
}

int minimax(game_state *game, int depth, int alpha, int beta) {
  // Check if the game is over
  int winner = check_winner(game);
  if (winner != 0) {
    return winner * (depth + 1);
  }

  // Check if the game is a draw
  int draw = 1;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == 0) {
        draw = 0;
        break;
      }
    }
  }
  if (draw) {
    return 0;
  }

  // Get all possible moves for the current player
  int moves[BOARD_SIZE * BOARD_SIZE];
  int num_moves = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == 0) {
        moves[num_moves++] = i * BOARD_SIZE + j;
      }
    }
  }

  // Evaluate all possible moves
  int best_score = -1000;
  int best_move = -1;
  for (int i = 0; i < num_moves; i++) {
    // Make the move
    int move = moves[i];
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;
    game->board[row][col] = game->player;

    // Get the score for the move
    int score = -minimax(game, depth + 1, alpha, beta);

    // Undo the move
    game->board[row][col] = 0;

    // Update the best score and move
    if (score > best_score) {
      best_score = score;
      best_move = move;
    }

    // Alpha-beta pruning
    if (score > alpha) {
      alpha = score;
    }
    if (score >= beta) {
      break;
    }
  }

  return best_score;
}

int best_move(game_state *game) {
  int moves[BOARD_SIZE * BOARD_SIZE];
  int num_moves = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (game->board[i][j] == 0) {
        moves[num_moves++] = i * BOARD_SIZE + j;
      }
    }
  }

  int best_score = -1000;
  int best_move = -1;
  for (int i = 0; i < num_moves; i++) {
    // Make the move
    int move = moves[i];
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;
    game->board[row][col] = game->player;

    // Get the score for the move
    int score = -minimax(game, 0, -1000, 1000);

    // Undo the move
    game->board[row][col] = 0;

    // Update the best score and move
    if (score > best_score) {
      best_score = score;
      best_move = move;
    }
  }

  return best_move;
}

void play_game() {
  game_state game;

  // Initialize the game board
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      game.board[i][j] = 0;
    }
  }

  game.player = 1;
  game.winner = 0;

  // Game loop
  while (game.winner == 0) {
    // Print the game board
    print_board(&game);

    // Get the player's move
    int move;
    if (game.player == 1) {
      printf("Player 1's move: ");
      scanf("%d", &move);
    } else {
      move = best_move(&game);
      printf("Player 2's move: %d\n", move);
    }

    // Make the move
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;
    game.board[row][col] = game.player;

    // Check if the game is over
    game.winner = check_winner(&game);

    // Switch players
    game.player = -game.player;
  }

  // Print the game board
  print_board(&game);

  // Print the winner
  if (game.winner == 1) {
    printf("Player 1 wins!\n");
  } else if (game.winner == -1) {
    printf("Player 2 wins!\n");
  } else {
    printf("Draw!\n");
  }
}

int main() {
  srand(time(NULL));

  play_game();

  return 0;
}