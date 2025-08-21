//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// The chess board is represented as a 8x8 array of characters.
char board[8][8];

// The player to move is represented by a character ('w' for white, 'b' for black).
char player = 'w';

// The following function prints the chess board to the console.
void print_board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// The following function initializes the chess board to the starting position.
void initialize_board() {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (i == 1 || i == 6) {
                board[i][j] = 'p';
            } else if (i == 0 || i == 7) {
                switch (j) {
                    case 0:
                    case 7:
                        board[i][j] = 'r';
                        break;
                    case 1:
                    case 6:
                        board[i][j] = 'n';
                        break;
                    case 2:
                    case 5:
                        board[i][j] = 'b';
                        break;
                    case 3:
                        board[i][j] = 'q';
                        break;
                    case 4:
                        board[i][j] = 'k';
                        break;
                }
            } else {
                board[i][j] = ' ';
            }
        }
    }
}

// The following function moves a piece from one square to another.
void move_piece(int from_x, int from_y, int to_x, int to_y) {
    board[to_x][to_y] = board[from_x][from_y];
    board[from_x][from_y] = ' ';
}

// The following function checks if a move is valid.
int is_valid_move(int from_x, int from_y, int to_x, int to_y) {
    // Check if the move is within the bounds of the board.
    if (from_x < 0 || from_x > 7 || from_y < 0 || from_y > 7 || to_x < 0 || to_x > 7 || to_y < 0 || to_y > 7) {
        return 0;
    }

    // Check if the move is not to the same square.
    if (from_x == to_x && from_y == to_y) {
        return 0;
    }

    // Check if the square to move to is occupied by a piece of the same color.
    if (board[to_x][to_y] != ' ' && board[to_x][to_y] == board[from_x][from_y]) {
        return 0;
    }

    // Check if the move is legal for the piece.
    switch (board[from_x][from_y]) {
        case 'p':
            if (player == 'w') {
                if (to_x == from_x - 1 && to_y == from_y) {
                    return 1;
                } else if (to_x == from_x - 2 && to_y == from_y && from_x == 6) {
                    return 1;
                } else if (to_x == from_x - 1 && (to_y == from_y - 1 || to_y == from_y + 1) && board[to_x][to_y] != ' ') {
                    return 1;
                }
            } else {
                if (to_x == from_x + 1 && to_y == from_y) {
                    return 1;
                } else if (to_x == from_x + 2 && to_y == from_y && from_x == 1) {
                    return 1;
                } else if (to_x == from_x + 1 && (to_y == from_y - 1 || to_y == from_y + 1) && board[to_x][to_y] != ' ') {
                    return 1;
                }
            }
            break;
        case 'r':
            if (to_x == from_x || to_y == from_y) {
                return 1;
            }
            break;
        case 'n':
            if ((abs(to_x - from_x) == 2 && abs(to_y - from_y) == 1) || (abs(to_x - from_x) == 1 && abs(to_y - from_y) == 2)) {
                return 1;
            }
            break;
        case 'b':
            if (abs(to_x - from_x) == abs(to_y - from_y)) {
                return 1;
            }
            break;
        case 'q':
            if (to_x == from_x || to_y == from_y || abs(to_x - from_x) == abs(to_y - from_y)) {
                return 1;
            }
            break;
        case 'k':
            if (abs(to_x - from_x) <= 1 && abs(to_y - from_y) <= 1) {
                return 1;
            }
            break;
    }

    return 0;
}

// The following function checks if the game is over.
int is_game_over() {
    // Check if the king is in checkmate.
    int king_x = -1;
    int king_y = -1;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j] == ('w' == player ? 'k' : 'K')) {
                king_x = i;
                king_y = j;
                break;
            }
        }
    }

    if (king_x == -1 || king_y == -1) {
        return 1;
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (is_valid_move(i, j, king_x, king_y)) {
                return 0;
            }
        }
    }

    return 1;
}

// The following function plays a move for the current player.
void play_move() {
    // Get the move from the player.
    int from_x, from_y, to_x, to_y;
    printf("Enter your move (from x,y to x,y): ");
    scanf("%d %d %d %d", &from_x, &from_y, &to_x, &to_y);

    // Check if the move is valid.
    if (!is_valid_move(from_x, from_y, to_x, to_y)) {
        printf("Invalid move.\n");
        return;
    }

    // Move the piece.
    move_piece(from_x, from_y, to_x, to_y);

    // Change the player to move.
    player = (player == 'w' ? 'b' : 'w');
}

int main() {
    // Initialize the chess board.
    initialize_board();

    // Print the chess board.
    print_board();

    // Play the game.
    while (!is_game_over()) {
        // Play a move for the current player.
        play_move();

        // Print the chess board.
        print_board();
    }

    // Check who won the game.
    if (player == 'w') {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}