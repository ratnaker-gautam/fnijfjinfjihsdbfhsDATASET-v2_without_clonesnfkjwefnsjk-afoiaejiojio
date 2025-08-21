//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4
#define TOTAL_PAIRS (SIZE * SIZE) / 2

typedef struct {
    char symbol;
    int revealed;
} Card;

void init_board(Card board[SIZE][SIZE]);
void shuffle_board(Card board[SIZE][SIZE]);
void print_board(Card board[SIZE][SIZE]);
int reveal_card(Card board[SIZE][SIZE], int x, int y);
int check_match(Card board[SIZE][SIZE], int x1, int y1, int x2, int y2);
int all_revealed(Card board[SIZE][SIZE]);

int main() {
    Card board[SIZE][SIZE];
    char input[10];
    int x1, y1, x2, y2;
    int match_found = 0;

    srand(time(NULL));
    init_board(board);
    shuffle_board(board);

    while (!all_revealed(board)) {
        print_board(board);
        printf("Enter coordinates of first card (row col): ");
        fgets(input, sizeof(input), stdin);
        sscanf(input, "%d %d", &x1, &y1);
        x1--; y1--; // Convert to 0-based index

        if (reveal_card(board, x1, y1) == 0) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        print_board(board);

        printf("Enter coordinates of second card (row col): ");
        fgets(input, sizeof(input), stdin);
        sscanf(input, "%d %d", &x2, &y2);
        x2--; y2--; // Convert to 0-based index

        if (reveal_card(board, x2, y2) == 0) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        print_board(board);

        if (check_match(board, x1, y1, x2, y2)) {
            printf("Match found!\n");
            match_found = 1;
        } else {
            printf("No match. Try again.\n");
            board[x1][y1].revealed = 0;
            board[x2][y2].revealed = 0;
        }
    }

    printf("You found all pairs!\n");
    return 0;
}

void init_board(Card board[SIZE][SIZE]) {
    char symbols[TOTAL_PAIRS] = {'A', 'A', 'B', 'B', 'C', 'C', 'D', 'D'};
    int k = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (k < TOTAL_PAIRS) {
                board[i][j].symbol = symbols[k++];
                board[i][j].revealed = 0;
            }
        }
    }
}

void shuffle_board(Card board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE * SIZE; i++) {
        int r1 = rand() % (SIZE * SIZE);
        int r2 = rand() % (SIZE * SIZE);
        Card temp = board[r1 / SIZE][r1 % SIZE];
        board[r1 / SIZE][r1 % SIZE] = board[r2 / SIZE][r2 % SIZE];
        board[r2 / SIZE][r2 % SIZE] = temp;
    }
}

void print_board(Card board[SIZE][SIZE]) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j].revealed) {
                printf("%c ", board[i][j].symbol);
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int reveal_card(Card board[SIZE][SIZE], int x, int y) {
    if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || board[x][y].revealed) {
        return 0; // Invalid move
    }
    board[x][y].revealed = 1;
    return 1; // Card revealed
}

int check_match(Card board[SIZE][SIZE], int x1, int y1, int x2, int y2) {
    return (x1 != x2 || y1 != y2) && (board[x1][y1].symbol == board[x2][y2].symbol);
}

int all_revealed(Card board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (!board[i][j].revealed) {
                return 0; // Not all pairs revealed
            }
        }
    }
    return 1; // All pairs revealed
}