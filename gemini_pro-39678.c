//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 4
#define NUM_PAIRS 8

typedef struct {
    int x;
    int y;
    int value;
    int revealed;
} Card;

Card board[BOARD_SIZE][BOARD_SIZE];
int player1_score;
int player2_score;
int current_player;

void initialize_board() {
    int values[NUM_PAIRS * 2];
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        values[i] = i / 2;
    }

    // Shuffle the values
    srand(time(NULL));
    for (int i = 0; i < NUM_PAIRS * 2; i++) {
        int j = rand() % (NUM_PAIRS * 2);
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }

    // Place the values on the board
    int index = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].x = i;
            board[i][j].y = j;
            board[i][j].value = values[index];
            board[i][j].revealed = 0;
            index++;
        }
    }
}

void print_board() {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%2d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].revealed) {
                printf("%2d ", board[i][j].value);
            } else {
                printf("## ");
            }
        }
        printf("\n");
    }
}

int get_input() {
    int x, y;
    printf("Player %d, enter the coordinates of the card you want to reveal (x, y): ", current_player + 1);
    scanf("%d %d", &x, &y);
    return x * BOARD_SIZE + y;
}

int check_match(int card1, int card2) {
    return board[card1 / BOARD_SIZE][card1 % BOARD_SIZE].value == board[card2 / BOARD_SIZE][card2 % BOARD_SIZE].value;
}

void update_scores(int card1, int card2) {
    if (check_match(card1, card2)) {
        if (current_player == 0) {
            player1_score++;
        } else {
            player2_score++;
        }
        board[card1 / BOARD_SIZE][card1 % BOARD_SIZE].revealed = 1;
        board[card2 / BOARD_SIZE][card2 % BOARD_SIZE].revealed = 1;
    }
}

int main() {
    initialize_board();

    while (1) {
        print_board();

        int card1 = get_input();
        board[card1 / BOARD_SIZE][card1 % BOARD_SIZE].revealed = 1;

        print_board();

        int card2 = get_input();
        board[card2 / BOARD_SIZE][card2 % BOARD_SIZE].revealed = 1;

        update_scores(card1, card2);

        if (player1_score + player2_score == NUM_PAIRS) {
            break;
        }

        current_player = (current_player + 1) % 2;
    }

    if (player1_score > player2_score) {
        printf("Player 1 wins!\n");
    } else if (player2_score > player1_score) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}