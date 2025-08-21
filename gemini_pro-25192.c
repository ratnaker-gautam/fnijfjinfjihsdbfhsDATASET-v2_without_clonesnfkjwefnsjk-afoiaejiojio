//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: mathematical
// Chessboard dimensions
#define BOARD_SIZE 8
#define MAX_LEN 200
#define MAX_MOVES 100

// Player and cell types
typedef enum { EMPTY, WHITE, BLACK, INVALID } cell_type;
int player_turn = WHITE;

// Board representation
cell_type board[BOARD_SIZE][BOARD_SIZE];

// Move representation
typedef struct {
    int x1, y1;  // From position
    int x2, y2;  // To position
    int cap_x, cap_y;  // Captured position
} move;

// Stack of moves
move move_stack[MAX_MOVES];
int move_count = 0;

// Function prototypes
void init_board();
void print_board();
int valid_move(move m);
void make_move(move m);
void undo_move();
int game_over();
void print_winner();

// Main function
int main() {
    init_board();
    print_board();

    while (!game_over()) {
        // Get player input
        move m;
        printf("Player %s's turn: ", player_turn == WHITE ? "White" : "Black");
        scanf("%d %d %d %d", &m.x1, &m.y1, &m.x2, &m.y2);

        // Validate move
        if (!valid_move(m)) {
            printf("Invalid move.\n");
            continue;
        }

        // Make move
        make_move(m);

        // Check if a capture was made
        if (m.cap_x != -1) {
            printf("Capture!\n");
        }

        // Print board
        print_board();

        // Switch player turn
        player_turn = player_turn == WHITE ? BLACK : WHITE;
    }

    // Print winner
    print_winner();

    return 0;
}

// Initializes the board to the starting position
void init_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    board[i][j] = BLACK;
                } else if (i >= 5) {
                    board[i][j] = WHITE;
                } else {
                    board[i][j] = EMPTY;
                }
            } else {
                board[i][j] = INVALID;
            }
        }
    }
}

// Prints the board to the console
void print_board() {
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j]) {
                case EMPTY:
                    printf("  ");
                    break;
                case WHITE:
                    printf("○ ");
                    break;
                case BLACK:
                    printf("● ");
                    break;
                case INVALID:
                    printf("## ");
                    break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

// Checks if a move is valid
int valid_move(move m) {
    // Check if the move is within the board bounds
    if (m.x1 < 0 || m.x1 >= BOARD_SIZE || m.y1 < 0 || m.y1 >= BOARD_SIZE ||
        m.x2 < 0 || m.x2 >= BOARD_SIZE || m.y2 < 0 || m.y2 >= BOARD_SIZE) {
        return 0;
    }

    // Check if the starting position is occupied by the current player's piece
    if (board[m.x1][m.y1] != player_turn) {
        return 0;
    }

    // Check if the ending position is empty or occupied by an opponent's piece
    if (board[m.x2][m.y2] != EMPTY && board[m.x2][m.y2] != player_turn) {
        return 0;
    }

    // Check if the move is a diagonal move of one square
    if (abs(m.x2 - m.x1) != abs(m.y2 - m.y1) || abs(m.x2 - m.x1) != 1) {
        return 0;
    }

    // Check if the move is a capture move
    if (abs(m.x2 - m.x1) == 2 && abs(m.y2 - m.y1) == 2) {
        // Check if the captured position is occupied by an opponent's piece
        if (board[m.x1 + (m.x2 - m.x1) / 2][m.y1 + (m.y2 - m.y1) / 2] != player_turn) {
            return 0;
        }

        // Set the captured position to empty
        m.cap_x = m.x1 + (m.x2 - m.x1) / 2;
        m.cap_y = m.y1 + (m.y2 - m.y1) / 2;
    } else {
        // Set the captured position to -1 to indicate no capture
        m.cap_x = -1;
        m.cap_y = -1;
    }

    return 1;
}

// Makes a move on the board
void make_move(move m) {
    // Move the piece to the new position
    board[m.x2][m.y2] = board[m.x1][m.y1];

    // Empty the starting position
    board[m.x1][m.y1] = EMPTY;

    // Capture an opponent's piece if necessary
    if (m.cap_x != -1) {
        board[m.cap_x][m.cap_y] = EMPTY;
    }

    // Push the move onto the stack
    move_stack[move_count++] = m;
}

// Undoes the last move
void undo_move() {
    // Pop the move from the stack
    move m = move_stack[--move_count];

    // Move the piece back to its starting position
    board[m.x1][m.y1] = board[m.x2][m.y2];

    // Reoccupy the ending position with the captured piece if necessary
    if (m.cap_x != -1) {
        board[m.cap_x][m.cap_y] = player_turn == WHITE ? BLACK : WHITE;
    }

    // Empty the ending position
    board[m.x2][m.y2] = EMPTY;
}

// Checks if the game is over
int game_over() {
    // Check if there are no valid moves for the current player
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == player_turn) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        move m = { i, j, k, l, -1, -1 };
                        if (valid_move(m)) {
                            return 0;
                        }
                    }
                }
            }
        }
    }

    return 1;
}

// Prints the winner of the game
void print_winner() {
    printf("Player %s wins!\n", player_turn == WHITE ? "White" : "Black");
}