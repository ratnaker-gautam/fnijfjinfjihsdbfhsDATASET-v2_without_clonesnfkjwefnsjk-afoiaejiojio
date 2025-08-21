//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4

int main() {
    int board[SIZE][SIZE];
    int i, j, k, l, m, n, o, p, q, r, s, t, u, v, w, x, y, z;
    int player1, player2, turn, choice, cards, matches, guesses;

    // Initialize the board
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Set the random seed
    srand(time(NULL));

    // Place the cards on the board
    for (i = 0; i < SIZE * SIZE / 2; i++) {
        do {
            j = rand() % SIZE;
            k = rand() % SIZE;
        } while (board[j][k] != 0);
        board[j][k] = i + 1;
        do {
            l = rand() % SIZE;
            m = rand() % SIZE;
        } while (board[l][m] != 0);
        board[l][m] = i + 1;
    }

    // Start the game
    player1 = 1;
    player2 = 2;
    turn = player1;
    cards = SIZE * SIZE;
    matches = 0;
    guesses = 0;
    
    while (cards > 0) {
        // Print the board
        printf("\n");
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (board[i][j] == 0) {
                    printf("  ");
                } else {
                    printf("%d ", board[i][j]);
                }
            }
            printf("\n");
        }

        // Get the player's choice
        do {
            printf("Player %d's turn: ", turn);
            scanf("%d", &choice);
        } while (choice < 1 || choice > SIZE * SIZE || board[choice / SIZE][choice % SIZE] == 0);

        // Flip the card
        board[choice / SIZE][choice % SIZE] = 0;

        // Check for a match
        if (guesses % 2 == 0) {
            n = choice / SIZE;
            o = choice % SIZE;
            p = q = r = s = t = u = v = w = x = y = z = 0;
            for (i = 0; i < SIZE; i++) {
                if (board[i][o] == board[n][o]) {
                    p++;
                }
                if (board[n][i] == board[n][o]) {
                    q++;
                }
                if (board[i][(o + i) % SIZE] == board[n][o]) {
                    r++;
                }
                if (board[i][(SIZE + o - i) % SIZE] == board[n][o]) {
                    s++;
                }
                if (board[(n + i) % SIZE][o] == board[n][o]) {
                    t++;
                }
                if (board[n][(o + i) % SIZE] == board[n][o]) {
                    u++;
                }
                if (board[(n + i) % SIZE][(o + i) % SIZE] == board[n][o]) {
                    v++;
                }
                if (board[(n + i) % SIZE][(SIZE + o - i) % SIZE] == board[n][o]) {
                    w++;
                }
                if (board[(SIZE + n - i) % SIZE][o] == board[n][o]) {
                    x++;
                }
                if (board[n][(SIZE + o - i) % SIZE] == board[n][o]) {
                    y++;
                }
                if (board[(SIZE + n - i) % SIZE][(o + i) % SIZE] == board[n][o]) {
                    z++;
                }
            }
            if (p == SIZE || q == SIZE || r == SIZE || s == SIZE || t == SIZE || u == SIZE || v == SIZE || w == SIZE || x == SIZE || y == SIZE || z == SIZE) {
                matches++;
                cards -= 2;
                if (cards == 0) {
                    printf("Player %d wins!\n", turn);
                    return 0;
                }
                turn = turn == player1 ? player2 : player1;
                guesses = 0;
            } else {
                guesses++;
            }
        } else {
            n = choice / SIZE;
            o = choice % SIZE;
            for (i = 0; i < SIZE; i++) {
                if (board[i][o] == board[n][o] && (i != n)) {
                    matches++;
                    cards -= 2;
                    if (cards == 0) {
                        printf("Player %d wins!\n", turn);
                        return 0;
                    }
                    turn = turn == player1 ? player2 : player1;
                    guesses = 0;
                    break;
                }
                if (board[n][i] == board[n][o] && (i != o)) {
                    matches++;
                    cards -= 2;
                    if (cards == 0) {
                        printf("Player %d wins!\n", turn);
                        return 0;
                    }
                    turn = turn == player1 ? player2 : player1;
                    guesses = 0;
                    break;
                }
            }
            if (guesses % 2 == 1) {
                board[n][o] = board[choice / SIZE][choice % SIZE];
            }
        }
    }

    return 0;
}