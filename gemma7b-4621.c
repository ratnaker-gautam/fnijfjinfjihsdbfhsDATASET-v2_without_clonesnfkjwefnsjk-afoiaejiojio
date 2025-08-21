//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3
#define EMPTY_SPOT -1

// Player marker
#define PLAYER_X 1
#define PLAYER_O 2

// Game board
int board[BOARD_SIZE][BOARD_SIZE] = {{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
	{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT},
	{EMPTY_SPOT, EMPTY_SPOT, EMPTY_SPOT}
};

// Game rules
int move_available(int x, int y) {
	return board[x][y] == EMPTY_SPOT;
}

int game_over() {
	// Check for win
	for (int i = 0; i < BOARD_SIZE; i++) {
		if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != EMPTY_SPOT) {
			return board[0][i] - PLAYER_X;
		}
		if (board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0] != EMPTY_SPOT) {
			return board[i][0] - PLAYER_X;
		}
	}

	// Check for draw
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			if (board[i][j] == EMPTY_SPOT) {
				return 0;
			}
		}
	}

	// No winner or draw, game over
	return -1;
}

int main() {
	// Seed random number generator
	srand(time(NULL));

	// Initialize game board
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			board[i][j] = EMPTY_SPOT;
		}
	}

	// Game loop
	int game_state = 0;
	while (game_state != -1) {
		// Player's move
		int x = rand() % BOARD_SIZE;
		int y = rand() % BOARD_SIZE;

		// Check if move is available
		if (!move_available(x, y)) {
			continue;
		}

		// Place marker on board
		board[x][y] = PLAYER_X;

		// Check if game is over
		game_state = game_over();

		// Draw game board
		for (int i = 0; i < BOARD_SIZE; i++) {
			for (int j = 0; j < BOARD_SIZE; j++) {
				printf("%c ", board[i][j] == PLAYER_X ? 'X' : board[i][j] == PLAYER_O ? 'O' : '.');
			}
			printf("\n");
		}

		// Human's turn
		printf("Your turn.\n");
	}

	// Game over message
	printf("Game over! The winner is player %d.\n", game_state);

	return 0;
}