//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: Linus Torvalds
#define FOR(i,a,b) for (int i = (a); i < (b); ++i)
#define REP(i,N) FOR(i,0,N)

#define DBG(str) lol, printf(str)

char board[3][3];  
int scr;  

void welcome(void) {
	printf("Hello and welcome to Linus Torvalds's Tic Tac Toe AI example program!\n");
	printf("I am your opponent, and I will do my best to beat you.\n");
	printf("Good luck!\n\n");
}

void init_board(void) {
	REP(i,3) {
		REP(j,3) {
			board[i][j] = ' ';
		}
	}
	scr = 0;
}

void print_board(void) {
	printf("\n");
	REP(i,3) {
		REP(j,3) {
			printf("%c ", board[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

int check_winner(void) {
	int i, j;

	// Check rows
	REP(i,3) {
		if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
			return board[i][0];
		}
	}

	// Check columns
	REP(i,3) {
		if (board[0][i] != ' ' && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
			return board[0][i];
		}
	}

	// Check diagonals
	if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
		return board[0][0];
	}
	if (board[0][2] != ' ' && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
		return board[0][2];
	}

	return 0;
}

void human_move(void) {
	int x, y;

	while (1) {
		printf("Enter your move (row, column): ");
		scanf(" %d %d", &x, &y);

		if (x < 1 || x > 3 || y < 1 || y > 3) {
			printf("Invalid move. Please enter a valid move.");
		} else if (board[x-1][y-1] != ' ') {
			printf("That square is already taken. Please enter a valid move.");
		} else {
			board[x-1][y-1] = 'X';
			break;
		}
	}
}

void computer_move(void) {
	int i, j;
	int best_score;
	int best_move_x;
	int best_move_y;

	// Find the best move for the computer

	best_score = -10000;
	REP(i,3) {
		REP(j,3) {
			if (board[i][j] == ' ') {
				board[i][j] = 'O';
				int score = minimax(1, -10000, 10000);
				board[i][j] = ' ';

				if (score > best_score) {
					best_score = score;
					best_move_x = i;
					best_move_y = j;
				}
			}
		}
	}

	// Make the move
	board[best_move_x][best_move_y] = 'O';
}

int minimax(int depth, int alpha, int beta) {
	int i, j;

	// Check for a winner

	int winner = check_winner();

	if (winner == 'X') {
		return -1;
	} else if (winner == 'O') {
		return 1;
	} else if (winner == 0) {
		draw();
		return 0;
	}

	// Find the best move for the current player

	int best_score;

	if (depth % 2 == 0) {
		best_score = -10000;
	} else {
		best_score = 10000;
	}

	REP(i,3) {
		REP(j,3) {
			if (board[i][j] == ' ') {
				if (depth % 2 == 0) {
					board[i][j] = 'O';
					int score = minimax(depth + 1, alpha, beta);
					board[i][j] = ' ';

					if (score > best_score) {
						best_score = score;

						if (best_score >= beta) {
							return best_score;
						}

						if (best_score > alpha) {
							alpha = best_score;
						}
					}
				} else {
					board[i][j] = 'X';
					int score = minimax(depth + 1, alpha, beta);
					board[i][j] = ' ';

					if (score < best_score) {
						best_score = score;

						if (best_score <= alpha) {
							return best_score;
						}

						if (best_score < beta) {
							beta = best_score;
						}
					}
				}
			}
		}
	}

	return best_score;
}

void draw(void) {
	printf("\nIt's a draw!\n");
}

void game_over(void) {
	int winner = check_winner();

	if (winner == 'X') {
		printf("\nYou win!\n");
	} else if (winner == 'O') {
		printf("\nI win!\n");
	} else {
		printf("\nIt's a draw!\n");
	}
}

int main(void) {
	welcome();
	init_board();
	print_board();

	while (1) {
		human_move();
		print_board();

		int winner = check_winner();
		if (winner != 0) {
			game_over();
			break;
		}

		computer_move();
		print_board();

		winner = check_winner();
		if (winner != 0) {
			game_over();
			break;
		}
	}

	return 0;
}