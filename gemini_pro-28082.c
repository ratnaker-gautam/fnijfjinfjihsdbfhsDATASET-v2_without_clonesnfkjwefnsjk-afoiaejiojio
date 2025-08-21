//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 16

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position position;
    int player;  // 1 or 2
} Piece;

typedef struct {
    Piece pieces[NUM_PIECES];
    int turn;  // 1 or 2
} Board;

// Initialize the board
void initBoard(Board *board) {
    for (int i = 0; i < NUM_PIECES; i++) {
        board->pieces[i].player = (i < 8) ? 1 : 2;
        board->pieces[i].position.x = (i % 4) + 2;
        board->pieces[i].position.y = (i / 4) + 2;
    }
    board->turn = 1;
}

// Print the board
void printBoard(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int pieceIndex = -1;
            for (int k = 0; k < NUM_PIECES; k++) {
                if (board->pieces[k].position.x == j && board->pieces[k].position.y == i) {
                    pieceIndex = k;
                    break;
                }
            }
            if (pieceIndex == -1) {
                printf(" . ");
            } else {
                printf(" %d ", board->pieces[pieceIndex].player);
            }
        }
        printf("\n");
    }
}

// Get the valid moves for a piece
int getValidMoves(Board *board, Piece *piece, Position *moves) {
    int numMoves = 0;
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++) {
        int newX = piece->position.x + dx[i];
        int newY = piece->position.y + dy[i];
        if (newX >= 1 && newX <= BOARD_SIZE && newY >= 1 && newY <= BOARD_SIZE) {
            int pieceIndex = -1;
            for (int j = 0; j < NUM_PIECES; j++) {
                if (board->pieces[j].position.x == newX && board->pieces[j].position.y == newY) {
                    pieceIndex = j;
                    break;
                }
            }
            if (pieceIndex == -1 || board->pieces[pieceIndex].player != piece->player) {
                moves[numMoves].x = newX;
                moves[numMoves].y = newY;
                numMoves++;
            }
        }
    }
    return numMoves;
}

// Make a move
void makeMove(Board *board, Position *move) {
    int pieceIndex = -1;
    for (int i = 0; i < NUM_PIECES; i++) {
        if (board->pieces[i].position.x == move->x && board->pieces[i].position.y == move->y) {
            pieceIndex = i;
            break;
        }
    }
    if (pieceIndex == -1) {
        return;
    }
    board->pieces[pieceIndex].position.x = move->x;
    board->pieces[pieceIndex].position.y = move->y;
    board->turn = 3 - board->turn;
}

// Check if the game is over
int isGameOver(Board *board) {
    int player1Count = 0;
    int player2Count = 0;
    for (int i = 0; i < NUM_PIECES; i++) {
        if (board->pieces[i].player == 1) {
            player1Count++;
        } else {
            player2Count++;
        }
    }
    if (player1Count == 0 || player2Count == 0) {
        return 1;
    }
    return 0;
}

// Get the winner
int getWinner(Board *board) {
    int player1Count = 0;
    int player2Count = 0;
    for (int i = 0; i < NUM_PIECES; i++) {
        if (board->pieces[i].player == 1) {
            player1Count++;
        } else {
            player2Count++;
        }
    }
    if (player1Count > player2Count) {
        return 1;
    } else if (player2Count > player1Count) {
        return 2;
    } else {
        return 0;
    }
}

// Play the game
void playGame() {
    Board board;
    initBoard(&board);
    while (!isGameOver(&board)) {
        printBoard(&board);
        printf("Player %d's turn:\n", board.turn);
        int pieceIndex;
        do {
            printf("Enter the piece you want to move (1-16): ");
            scanf("%d", &pieceIndex);
        } while (pieceIndex < 1 || pieceIndex > NUM_PIECES || board.pieces[pieceIndex - 1].player != board.turn);
        Position moves[4];
        int numMoves = getValidMoves(&board, &board.pieces[pieceIndex - 1], moves);
        if (numMoves == 0) {
            printf("No valid moves for this piece. Skipping turn.\n");
            continue;
        }
        int moveIndex;
        do {
            printf("Enter the move you want to make (1-%d): ", numMoves);
            scanf("%d", &moveIndex);
        } while (moveIndex < 1 || moveIndex > numMoves);
        makeMove(&board, &moves[moveIndex - 1]);
    }
    printBoard(&board);
    int winner = getWinner(&board);
    if (winner == 0) {
        printf("Tie game!\n");
    } else {
        printf("Player %d wins!\n", winner);
    }
}

int main() {
    srand(time(NULL));
    playGame();
    return 0;
}