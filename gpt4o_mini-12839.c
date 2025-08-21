//GPT-4o-mini DATASET v1.0 Category: Memory Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_PAIR 8
#define BOARD_SIZE 4 // 4x4 board
#define EMPTY ' '

char board[BOARD_SIZE][BOARD_SIZE];
char icons[MAX_PAIR] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
char revealed[BOARD_SIZE][BOARD_SIZE];

void init_board() {
    int index = 0;
    int pairs = 0;
    char temp_board[BOARD_SIZE][BOARD_SIZE];

    // Filling the temp board with icons
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            temp_board[i][j] = EMPTY;
        }
    }

    while (pairs < MAX_PAIR) {
        for (int i = 0; i < 2; i++) {
            do {
                index = rand() % (BOARD_SIZE * BOARD_SIZE);
            } while (temp_board[index / BOARD_SIZE][index % BOARD_SIZE] != EMPTY);
            temp_board[index / BOARD_SIZE][index % BOARD_SIZE] = icons[pairs];
        }
        pairs++;
    }

    // Copy temp board to the main board
    memcpy(board, temp_board, sizeof(board));
}

void print_board() {
    printf("\nCurrent Board:\n");
    printf("  0 1 2 3\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (revealed[i][j]) {
                printf("%c ", board[i][j]);
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
}

int is_winner() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (revealed[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

void reset_revealed() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            revealed[i][j] = 0;
        }
    }
}

int main() {
    int first_x, first_y, second_x, second_y;
    srand(time(NULL));
    reset_revealed();
    init_board();

    printf("Welcome to the Memory Game!\n");
    printf("You will need to match pairs of icons.\n");

    while (1) {
        print_board();
        printf("Select first card (row and column): ");
        scanf("%d %d", &first_x, &first_y);
        if (first_x < 0 || first_x >= BOARD_SIZE || first_y < 0 || first_y >= BOARD_SIZE || revealed[first_x][first_y]) {
            printf("Invalid selection, try again.\n");
            continue;
        }
        
        revealed[first_x][first_y] = 1;
        print_board();
        
        printf("Select second card (row and column): ");
        scanf("%d %d", &second_x, &second_y);
        if (second_x < 0 || second_x >= BOARD_SIZE || second_y < 0 || second_y >= BOARD_SIZE || revealed[second_x][second_y] || (first_x == second_x && first_y == second_y)) {
            printf("Invalid selection, try again.\n");
            revealed[first_x][first_y] = 0; // Hide first selection again
            continue;
        }

        revealed[second_x][second_y] = 1;
        print_board();
        
        // Check if they match
        if (board[first_x][first_y] != board[second_x][second_y]) {
            printf("Not a match! Try again.\n");
            sleep(2); // Pause before hiding the cards again
            revealed[first_x][first_y] = 0;
            revealed[second_x][second_y] = 0;
        } else {
            printf("It's a match!\n");
        }

        if (is_winner()) {
            print_board();
            printf("Congratulations! You've matched all pairs!\n");
            break;
        }
    }

    return 0;
}