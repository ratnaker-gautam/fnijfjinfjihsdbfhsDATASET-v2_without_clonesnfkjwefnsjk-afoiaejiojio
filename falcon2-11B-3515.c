//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the board
typedef struct board {
    int cells[3][3];
} board;

// Define the possible moves
typedef enum {
    EMPTY,
    X,
    O
} move;

// Function to print the board
void print_board(board b) {
    printf("  |  |  \n");
    printf(" %c | %c | %c \n", b.cells[0][0], b.cells[0][1], b.cells[0][2]);
    printf("  |  |  \n");
    printf("  |  |  \n");
    printf(" %c | %c | %c \n", b.cells[1][0], b.cells[1][1], b.cells[1][2]);
    printf("  |  |  \n");
    printf("  |  |  \n");
}

// Function to check if the game is over
bool game_over(board b) {
    int rows[3] = {0, 0, 0};
    int cols[3] = {0, 0, 0};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b.cells[i][j] == X || b.cells[i][j] == O) {
                rows[i]++;
                cols[j]++;
            }
        }
    }
    if (rows[0] == 3 || rows[1] == 3 || rows[2] == 3) {
        return true;
    }
    if (cols[0] == 3 || cols[1] == 3 || cols[2] == 3) {
        return true;
    }
    if (b.cells[0][0] == b.cells[1][1] && b.cells[0][0]!= EMPTY) {
        return true;
    }
    if (b.cells[0][2] == b.cells[1][1] && b.cells[0][2]!= EMPTY) {
        return true;
    }
    if (b.cells[2][0] == b.cells[1][1] && b.cells[2][0]!= EMPTY) {
        return true;
    }
    if (b.cells[2][2] == b.cells[1][1] && b.cells[2][2]!= EMPTY) {
        return true;
    }
    return false;
}

// Function to check if a move is valid
bool is_valid_move(board b, move m) {
    int i, j;
    if (m == X) {
        i = 0;
        j = 0;
    } else {
        i = 0;
        j = 2;
    }
    while (i < 3 && b.cells[i][j] == EMPTY) {
        i++;
    }
    if (i == 3) {
        return false;
    }
    while (j >= 0 && j < 3 && b.cells[i][j] == EMPTY) {
        j++;
    }
    if (j == 3) {
        return false;
    }
    if (i == 0 && j == 0) {
        b.cells[i][j] = m;
    } else if (i == 0 && j == 2) {
        b.cells[i][j] = m;
    } else if (i == 2 && j == 0) {
        b.cells[i][j] = m;
    } else if (i == 2 && j == 2) {
        b.cells[i][j] = m;
    } else {
        return false;
    }
    return true;
}

// Function to make a move
void make_move(board b, move m) {
    if (is_valid_move(b, m)) {
        b.cells[0][0] = m;
    }
}

// Function to make the computer's move
move computer_move(board b) {
    move m;
    if (game_over(b)) {
        return EMPTY;
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (b.cells[i][j] == EMPTY) {
                m = X;
                if (is_valid_move(b, X)) {
                    b.cells[i][j] = X;
                    if (game_over(b)) {
                        return X;
                    } else {
                        m = O;
                    }
                } else {
                    m = O;
                    if (is_valid_move(b, O)) {
                        b.cells[i][j] = O;
                        if (game_over(b)) {
                            return O;
                        } else {
                            m = EMPTY;
                        }
                    } else {
                        m = EMPTY;
                    }
                }
            }
        }
    }
    return m;
}

// Function to play the game
int main() {
    board b;
    printf("Welcome to paranoid Tic Tac Toe! \n");
    while (!game_over(b)) {
        print_board(b);
        printf("Enter your move (1-3, 1-3): ");
        int x, y;
        scanf("%d %d", &x, &y);
        if (x > 3 || y > 3 || x < 1 || y < 1) {
            printf("Invalid move! \n");
            continue;
        }
        move m = (x < 3? O : X);
        if (is_valid_move(b, m)) {
            b.cells[x-1][y-1] = m;
        } else {
            printf("Invalid move! \n");
            continue;
        }
        if (m == EMPTY) {
            printf("Invalid move! \n");
            continue;
        }
        make_move(b, m);
        if (m == X) {
            printf("Computer's move: ");
            m = computer_move(b);
        } else {
            printf("Computer's move: ");
            m = computer_move(b);
        }
        if (m == X) {
            b.cells[0][0] = m;
        } else {
            b.cells[2][2] = m;
        }
        print_board(b);
    }
    if (game_over(b)) {
        if (b.cells[0][0] == b.cells[1][1] && b.cells[0][0]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[2][0] == b.cells[1][1] && b.cells[2][0]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[0][2] == b.cells[1][1] && b.cells[0][2]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[2][2] == b.cells[1][1] && b.cells[2][2]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[0][0] == b.cells[0][2] && b.cells[0][0]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[2][0] == b.cells[2][2] && b.cells[2][0]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[0][1] == b.cells[1][1] && b.cells[0][1]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[2][1] == b.cells[1][1] && b.cells[2][1]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[0][0] == b.cells[1][1] && b.cells[0][0]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[2][0] == b.cells[1][1] && b.cells[2][0]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[0][2] == b.cells[1][1] && b.cells[0][2]!= EMPTY) {
            printf("Computer wins! \n");
        } else if (b.cells[2][2] == b.cells[1][1] && b.cells[2][2]!= EMPTY) {
            printf("Computer wins! \n");
        } else {
            printf("You win! \n");
        }
    }
    return 0;
}