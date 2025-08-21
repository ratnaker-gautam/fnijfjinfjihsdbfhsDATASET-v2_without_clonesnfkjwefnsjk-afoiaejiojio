//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <unistd.h>

// Game board
char board[3][3];

// Player symbols
#define PLAYER1 'X'
#define PLAYER2 'O'

// Game status
enum game_status {
  IN_PROGRESS,
  PLAYER1_WIN,
  PLAYER2_WIN,
  DRAW
};

// Thread data
struct thread_data {
  int player;
  int move;
};

// Mutex for board access
pthread_mutex_t board_mutex;

// Condition variable for player turns
pthread_cond_t player1_turn;
pthread_cond_t player2_turn;

// Function to check if a player has won
enum game_status check_win(char player) {
  // Check rows
  for (int i = 0; i < 3; i++) {
    if (board[i][0] == player && board[i][1] == player && board[i][2] == player) {
      return player == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
    }
  }

  // Check columns
  for (int i = 0; i < 3; i++) {
    if (board[0][i] == player && board[1][i] == player && board[2][i] == player) {
      return player == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
    }
  }

  // Check diagonals
  if (board[0][0] == player && board[1][1] == player && board[2][2] == player) {
    return player == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
  } else if (board[0][2] == player && board[1][1] == player && board[2][0] == player) {
    return player == PLAYER1 ? PLAYER1_WIN : PLAYER2_WIN;
  }

  // Check for draw
  bool draw = true;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] == ' ') {
        draw = false;
      }
    }
  }

  return draw ? DRAW : IN_PROGRESS;
}

// Function to print the game board
void print_board() {
  printf("\n");
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (board[i][j] != ' ') {
        printf("%c", board[i][j]);
      } else {
        printf(".");
      }
      printf(" ");
    }
    printf("\n");
  }
  printf("\n");
}

// Function to get a valid move from a player
int get_move(int player) {
  int move;
  while (true) {
    printf("Player %d, enter your move (1-9): ", player);
    scanf("%d", &move);
    if (move < 1 || move > 9) {
      printf("Invalid move. Please enter a number between 1 and 9.\n");
    } else {
      int row = (move - 1) / 3;
      int col = (move - 1) % 3;
      if (board[row][col] != ' ') {
        printf("That square is already taken. Please choose another.\n");
      } else {
        break;
      }
    }
  }

  return move;
}

// Function to make a move on the board
void make_move(int player, int move) {
  int row = (move - 1) / 3;
  int col = (move - 1) % 3;

  pthread_mutex_lock(&board_mutex);
  board[row][col] = player == PLAYER1 ? PLAYER1 : PLAYER2;
  pthread_mutex_unlock(&board_mutex);

  // Signal the other player's turn
  if (player == PLAYER1) {
    pthread_cond_signal(&player2_turn);
  } else {
    pthread_cond_signal(&player1_turn);
  }
}

// Thread function for Player 1
void *player1_thread(void *arg) {
  int player = PLAYER1;

  while (true) {
    // Wait for player 1's turn
    pthread_mutex_lock(&board_mutex);
    while (check_win(player) != IN_PROGRESS) {
      pthread_cond_wait(&player1_turn, &board_mutex);
    }
    pthread_mutex_unlock(&board_mutex);

    // Get a valid move from player 1
    int move = get_move(player);

    // Make the move on the board
    make_move(player, move);

    // Check if player 1 has won
    enum game_status status = check_win(player);
    if (status == PLAYER1_WIN) {
      printf("Player 1 wins!\n");
      break;
    } else if (status == DRAW) {
      printf("Draw!\n");
      break;
    }
  }

  return NULL;
}

// Thread function for Player 2
void *player2_thread(void *arg) {
  int player = PLAYER2;

  while (true) {
    // Wait for player 2's turn
    pthread_mutex_lock(&board_mutex);
    while (check_win(player) != IN_PROGRESS) {
      pthread_cond_wait(&player2_turn, &board_mutex);
    }
    pthread_mutex_unlock(&board_mutex);

    // Get a valid move from player 2
    int move = get_move(player);

    // Make the move on the board
    make_move(player, move);

    // Check if player 2 has won
    enum game_status status = check_win(player);
    if (status == PLAYER2_WIN) {
      printf("Player 2 wins!\n");
      break;
    } else if (status == DRAW) {
      printf("Draw!\n");
      break;
    }
  }

  return NULL;
}

int main() {
  // Initialize game board
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      board[i][j] = ' ';
    }
  }

  // Initialize mutex and condition variables
  pthread_mutex_init(&board_mutex, NULL);
  pthread_cond_init(&player1_turn, NULL);
  pthread_cond_init(&player2_turn, NULL);

  // Create player threads
  pthread_t player1, player2;
  pthread_create(&player1, NULL, player1_thread, NULL);
  pthread_create(&player2, NULL, player2_thread, NULL);

  // Wait for both threads to finish
  pthread_join(player1, NULL);
  pthread_join(player2, NULL);

  // Destroy mutex and condition variables
  pthread_mutex_destroy(&board_mutex);
  pthread_cond_destroy(&player1_turn);
  pthread_cond_destroy(&player2_turn);

  return 0;
}