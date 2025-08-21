//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

void initialize_board(char board[SIZE][SIZE]);
void print_board(char board[SIZE][SIZE]);
int is_valid_move(char board[SIZE][SIZE], int src_x, int src_y, int dst_x, int dst_y);
void make_move(char board[SIZE][SIZE], int src_x, int src_y, int dst_x, int dst_y);
void get_random_move(int *src_x, int *src_y, int *dst_x, int *dst_y, char board[SIZE][SIZE]);
int game_over(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    int src_x, src_y, dst_x, dst_y;
    
    srand(time(NULL));

    initialize_board(board);
    
    while (!game_over(board)) {
        print_board(board);
        
        printf("Your move (size x size), e.g., 6 4 5 4: ");
        scanf("%d %d %d %d", &src_x, &src_y, &dst_x, &dst_y);
        
        if (is_valid_move(board, src_x, src_y, dst_x, dst_y)) {
            make_move(board, src_x, src_y, dst_x, dst_y);
        } else {
            printf("Oops! That's not a valid move! Try again.\n");
            continue;
        }
        
        if (game_over(board)) {
            print_board(board);
            printf("Game over! You've won! 🎉\n");
            break;
        }
        
        printf("AI's turn...\n");
        get_random_move(&src_x, &src_y, &dst_x, &dst_y, board);
        
        if (is_valid_move(board, src_x, src_y, dst_x, dst_y)) {
            printf("AI moves from (%d, %d) to (%d, %d)\n", src_x, src_y, dst_x, dst_y);
            make_move(board, src_x, src_y, dst_x, dst_y);
        }
        
        if (game_over(board)) {
            print_board(board);
            printf("Game over! The AI has won! 🤖\n");
            break;
        }
    }
    
    return 0;
}

void initialize_board(char board[SIZE][SIZE]) {
    const char *pieces = "rnbqkbnrpppppppp................................PPPPPPPPRNBQKBNR";
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = pieces[i * SIZE + j];
        }
    }
}

void print_board(char board[SIZE][SIZE]) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j] == '.' ? '.' : board[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(char board[SIZE][SIZE], int src_x, int src_y, int dst_x, int dst_y) {
    // Very simple validation (doesn't consider all rules!). 
    // Only checks if the destination square is empty or contains a piece of the opposite color.
    if (src_x < 0 || src_x >= SIZE || src_y < 0 || src_y >= SIZE ||
        dst_x < 0 || dst_x >= SIZE || dst_y < 0 || dst_y >= SIZE)
        return 0;
    
    return (board[dst_x][dst_y] == '.' || 
            (board[src_x][src_y] >= 'a' && board[dst_x][dst_y] <= 'Z') || 
            (board[src_x][src_y] <= 'Z' && board[dst_x][dst_y] >= 'a'));
}

void make_move(char board[SIZE][SIZE], int src_x, int src_y, int dst_x, int dst_y) {
    board[dst_x][dst_y] = board[src_x][src_y];
    board[src_x][src_y] = '.';
}

void get_random_move(int *src_x, int *src_y, int *dst_x, int *dst_y, char board[SIZE][SIZE]) {
    do {
        *src_x = rand() % SIZE;
        *src_y = rand() % SIZE;
        *dst_x = rand() % SIZE;
        *dst_y = rand() % SIZE;
    } while (!is_valid_move(board, *src_x, *src_y, *dst_x, *dst_y));
}

int game_over(char board[SIZE][SIZE]) {
    // Simplified game-over check (just checks for pawns)
    return !(board[0][0] == 'p' || board[7][0] == 'P');
}