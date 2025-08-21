//MISTRAL-7B DATASET v1.0 Category: Checkers Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define SIZE 10

typedef struct {
    int row;
    int col;
} point;

char board[SIZE][SIZE];
point p1, p2;
int game_over = 0;

void print_board() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void check_win(point p) {
    int i, j, count = 1;

    if (board[p.row][p.col] != 'X') {
        return;
    }

    for (i = p.row - 1; i >= 0 && count < 5; i--) {
        if (board[i][p.col] == 'X') {
            count++;
        } else {
            break;
        }
    }

    for (i = p.row + 1; i < SIZE && count < 5; i++) {
        if (board[i][p.col] == 'X') {
            count++;
        } else {
            break;
        }
    }

    for (j = p.col - 1; j >= 0 && count < 5; j--) {
        if (board[p.row][j] == 'X') {
            count++;
        } else {
            break;
        }
    }

    for (j = p.col + 1; j < SIZE && count < 5; j++) {
        if (board[p.row][j] == 'X') {
            count++;
        } else {
            break;
        }
    }

    if (count == 5) {
        printf("Player 1 wins!\n");
        game_over = 1;
    }
}

void make_move(point p) {
    if (game_over || board[p.row][p.col] != '\0') {
        return;
    }

    board[p.row][p.col] = 'X';
    check_win(p1);
    check_win(p2);
}

void get_input(point *p) {
    int r, c;
    char ch;

    do {
        printf("Enter the row and column of your move (1-%d, %d-%d): ", SIZE, 'A' + 1, 'A' + SIZE);
        scanf("%c%d", &ch, &c);

        r = isdigit(ch) ? c - 48 : ch - 'A';

        if (r < 0 || r > SIZE || c < 1 || c > SIZE) {
            printf("Invalid move. Try again.\n");
        }

        p->row = r;
        p->col = c;

    } while (r < 0 || r > SIZE || c < 1 || c > SIZE || board[r][c] != '\0');

    printf("You moved to (%d, %d).\n", p->row, p->col);
}

int main() {
    int i;

    for (i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = ' ';
        }
    }

    printf("Welcome to Checkers!\n");

    while (1) {
        get_input(&p1);
        make_move(p1);
        print_board();

        if (game_over) {
            break;
        }

        get_input(&p2);
        make_move(p2);
        print_board();

        if (game_over) {
            break;
        }
    }

    printf("Game over. Better luck next time!\n");

    return 0;
}