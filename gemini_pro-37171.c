//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: automated
#include <stdio.h>
#include <stdlib.h>

// Define the board size.
#define BOARD_SIZE 3

// Define the player symbols.
#define PLAYER_X 'X'
#define PLAYER_O 'O'

// Define the game states.
#define GAME_STATE_PLAYING 0
#define GAME_STATE_X_WINS 1
#define GAME_STATE_O_WINS 2
#define GAME_STATE_TIE 3

// Create the game board.
char board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game board.
void init_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = ' ';
    }
  }
}

// Print the game board.
void print_board() {
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      printf("%c ", board[i][j]);
    }
    printf("\n");
  }
}

// Check if a player has won.
int check_win() {
  // Check for rows.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
      return board[i][0] == PLAYER_X ? GAME_STATE_X_WINS : GAME_STATE_O_WINS;
    }
  }

  // Check for columns.
  for (int i = 0; i < BOARD_SIZE; i++) {
    if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
      return board[0][i] == PLAYER_X ? GAME_STATE_X_WINS : GAME_STATE_O_WINS;
    }
  }

  // Check for diagonals.
  if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
    return board[0][0] == PLAYER_X ? GAME_STATE_X_WINS : GAME_STATE_O_WINS;
  }
  if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
    return board[0][2] == PLAYER_X ? GAME_STATE_X_WINS : GAME_STATE_O_WINS;
  }

  // Check for tie.
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        return GAME_STATE_PLAYING;
      }
    }
  }

  return GAME_STATE_TIE;
}

// Get the AI's move.
int get_ai_move(int player) {
  // Create a list of all possible moves.
  int moves[BOARD_SIZE * BOARD_SIZE];
  int num_moves = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        moves[num_moves++] = i * BOARD_SIZE + j;
      }
    }
  }

  // Evaluate each move.
  int best_move = -1;
  int best_score = -10000;
  for (int i = 0; i < num_moves; i++) {
    int move = moves[i];
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;

    board[row][col] = player;

    int score = minimax(player == PLAYER_X ? PLAYER_O : PLAYER_X, 0);

    board[row][col] = ' ';

    if (score > best_score) {
      best_move = move;
      best_score = score;
    }
  }

  return best_move;
}

// Minimax algorithm.
int minimax(int player, int depth) {
  // Check if the game is over.
  int game_state = check_win();
  if (game_state != GAME_STATE_PLAYING) {
    return game_state == GAME_STATE_X_WINS ? -1 : (game_state == GAME_STATE_O_WINS ? 1 : 0);
  }

  // Create a list of all possible moves.
  int moves[BOARD_SIZE * BOARD_SIZE];
  int num_moves = 0;
  for (int i = 0; i < BOARD_SIZE; i++) {
    for (int j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == ' ') {
        moves[num_moves++] = i * BOARD_SIZE + j;
      }
    }
  }

  // Evaluate each move.
  int best_score = player == PLAYER_X ? -10000 : 10000;
  for (int i = 0; i < num_moves; i++) {
    int move = moves[i];
    int row = move / BOARD_SIZE;
    int col = move % BOARD_SIZE;

    board[row][col] = player;

    int score = -minimax(player == PLAYER_X ? PLAYER_O : PLAYER_X, depth + 1);

    board[row][col] = ' ';

    if (player == PLAYER_X) {
      best_score = best_score > score ? best_score : score;
    } else {
      best_score = best_score < score ? best_score : score;
    }
  }

  return best_score;
}

// Main game loop.
int main() {
  // Initialize the game board.
  init_board();

  // Print the game board.
  print_board();

  // Get the player's move.
  int player_move;
  do {
    printf("Enter your move (row, column): ");
    scanf("%d %d", &player_move, &player_move);
  } while (board[player_move / BOARD_SIZE][player_move % BOARD_SIZE] != ' ');

  // Place the player's move on the board.
  board[player_move / BOARD_SIZE][player_move % BOARD_SIZE] = PLAYER_X;

  // Print the game board.
  print_board();

  // Check if the game is over.
  int game_state = check_win();
  if (game_state != GAME_STATE_PLAYING) {
    if (game_state == GAME_STATE_X_WINS) {
      printf("You win!\n");
    } else if (game_state == GAME_STATE_O_WINS) {
      printf("You lose!\n");
    } else {
      printf("Tie!\n");
    }
    return 0;
  }

  // Get the AI's move.
  int ai_move = get_ai_move(PLAYER_O);

  // Place the AI's move on the board.
  board[ai_move / BOARD_SIZE][ai_move % BOARD_SIZE] = PLAYER_O;

  // Print the game board.
  print_board();

  // Check if the game is over.
  game_state = check_win();
  if (game_state != GAME_STATE_PLAYING) {
    if (game_state == GAME_STATE_X_WINS) {
      printf("You win!\n");
    } else if (game_state == GAME_STATE_O_WINS) {
      printf("You lose!\n");
    } else {
      printf("Tie!\n");
    }
    return 0;
  }

  // Go to the next turn.
  main();

  return 0;
}