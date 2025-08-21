//GEMINI-pro DATASET v1.0 Category: Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECES 12
#define MAX_MOVES 64

typedef enum {
    PIECE_EMPTY,
    PIECE_WHITE,
    PIECE_BLACK
} Piece;

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Piece piece;
    Position position;
} BoardPiece;

typedef struct {
    BoardPiece pieces[BOARD_SIZE][BOARD_SIZE];
    int turn;
    int moves_made;
    int game_over;
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->pieces[i][j].piece = PIECE_EMPTY;
            board->pieces[i][j].position.x = i;
            board->pieces[i][j].position.y = j;
        }
    }

    // Place the initial pieces
    board->pieces[3][3].piece = PIECE_WHITE;
    board->pieces[3][4].piece = PIECE_BLACK;
    board->pieces[4][3].piece = PIECE_BLACK;
    board->pieces[4][4].piece = PIECE_WHITE;

    board->turn = PIECE_WHITE;
    board->moves_made = 0;
    board->game_over = 0;
}

void print_board(Board *board) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board->pieces[i][j].piece) {
                case PIECE_EMPTY:
                    printf(". ");
                    break;
                case PIECE_WHITE:
                    printf("O ");
                    break;
                case PIECE_BLACK:
                    printf("X ");
                    break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(Board *board, Position *from, Position *to) {
    // Check if the move is within the board
    if (to->x < 0 || to->x >= BOARD_SIZE || to->y < 0 || to->y >= BOARD_SIZE) {
        return 0;
    }

    // Check if the move is to an empty square
    if (board->pieces[to->x][to->y].piece != PIECE_EMPTY) {
        return 0;
    }

    // Check if the move is a valid capture
    if (board->pieces[from->x][from->y].piece == board->turn) {
        int dx = to->x - from->x;
        int dy = to->y - from->y;

        if (dx == 0 || dy == 0) {
            return 0;
        }

        if (abs(dx) != abs(dy)) {
            return 0;
        }

        int x = from->x + dx / abs(dx);
        int y = from->y + dy / abs(dy);

        while (x != to->x || y != to->y) {
            if (board->pieces[x][y].piece == PIECE_EMPTY) {
                return 0;
            }

            if (board->pieces[x][y].piece == board->turn) {
                return 0;
            }

            x += dx / abs(dx);
            y += dy / abs(dy);
        }
    }

    return 1;
}

void make_move(Board *board, Position *from, Position *to) {
    // Move the piece
    board->pieces[to->x][to->y].piece = board->pieces[from->x][from->y].piece;
    board->pieces[from->x][from->y].piece = PIECE_EMPTY;

    // Capture any pieces
    int dx = to->x - from->x;
    int dy = to->y - from->y;

    if (dx == 0 || dy == 0) {
        return;
    }

    int x = from->x + dx / abs(dx);
    int y = from->y + dy / abs(dy);

    while (x != to->x || y != to->y) {
        if (board->pieces[x][y].piece != board->turn) {
            board->pieces[x][y].piece = PIECE_EMPTY;
        }

        x += dx / abs(dx);
        y += dy / abs(dy);
    }

    // Switch turns
    board->turn = (board->turn == PIECE_WHITE) ? PIECE_BLACK : PIECE_WHITE;

    // Increment the move count
    board->moves_made++;
}

int check_game_over(Board *board) {
    // Check if there are no more valid moves for either player
    int valid_moves = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->pieces[i][j].piece == board->turn) {
                for (int k = 0; k < BOARD_SIZE; k++) {
                    for (int l = 0; l < BOARD_SIZE; l++) {
                        if (is_valid_move(board, &board->pieces[i][j].position, &(Position){k, l})) {
                            valid_moves++;
                        }
                    }
                }
            }
        }
    }

    if (valid_moves == 0) {
        return 1;
    }

    // Check if there are no more pieces on the board
    int pieces_left = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->pieces[i][j].piece != PIECE_EMPTY) {
                pieces_left++;
            }
        }
    }

    if (pieces_left == 0) {
        return 1;
    }

    return 0;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new board
    Board board;
    init_board(&board);

    // Print the initial board
    print_board(&board);

    // Main game loop
    while (!board.game_over) {
        // Get the player's move
        Position from, to;

        printf("Enter the coordinates of the piece you want to move (x y): ");
        scanf("%d %d", &from.x, &from.y);

        printf("Enter the coordinates of the square you want to move to (x y): ");
        scanf("%d %d", &to.x, &to.y);

        // Check if the move is valid
        if (!is_valid_move(&board, &from, &to)) {
            printf("Invalid move!\n");
            continue;
        }

        // Make the move
        make_move(&board, &from, &to);

        // Print the board
        print_board(&board);

        // Check if the game is over
        board.game_over = check_game_over(&board);
    }

    // Print the final result
    if (board.moves_made == MAX_MOVES) {
        printf("Draw!\n");
    } else if (board.turn == PIECE_WHITE) {
        printf("Black wins!\n");
    } else {
        printf("White wins!\n");
    }

    return 0;
}