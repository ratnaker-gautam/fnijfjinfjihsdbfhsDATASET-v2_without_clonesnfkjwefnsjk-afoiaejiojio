//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 4
#define M 4

// Define the card structure
typedef struct {
    int number;
    char suit;
} card;

// Define the game board
card board[N][M];

// Define the player structure
typedef struct {
    char name[20];
    int score;
} player;

// Define the player array
player players[2];

// Function to initialize the game board
void init_board() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a deck of cards
    card deck[N * M];
    for (int i = 0; i < N * M; i++) {
        deck[i].number = i % N + 1;
        deck[i].suit = "SHDC"[i / N];
    }

    // Shuffle the deck
    for (int i = 0; i < N * M; i++) {
        int r = rand() % (N * M);
        card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal the cards to the board
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            board[i][j] = deck[i * M + j];
        }
    }
}

// Function to print the game board
void print_board() {
    printf("    ");
    for (int i = 0; i < M; i++) {
        printf("%d   ", i + 1);
    }
    printf("\n");
    printf("  +---+---+---+---+\n");
    for (int i = 0; i < N; i++) {
        printf("%d |", i + 1);
        for (int j = 0; j < M; j++) {
            printf(" %d%c |", board[i][j].number, board[i][j].suit);
        }
        printf("\n  +---+---+---+---+\n");
    }
}

// Function to get the player's move
int get_move(player *player) {
    int move;
    do {
        printf("%s, enter your move (row, column): ", player->name);
        scanf("%d, %d", &move, &move);
    } while (move < 1 || move > N || move < 1 || move > M);
    return move;
}

// Function to check if two cards match
int cards_match(card card1, card card2) {
    return card1.number == card2.number && card1.suit == card2.suit;
}

// Function to play the game
void play_game() {
    // Initialize the game board
    init_board();

    // Get the players' names
    printf("Player 1, enter your name: ");
    scanf("%s", players[0].name);
    printf("Player 2, enter your name: ");
    scanf("%s", players[1].name);

    // Initialize the players' scores
    players[0].score = 0;
    players[1].score = 0;

    // Print the game board
    print_board();

    // Start the game loop
    int turn = 0;
    while (1) {
        // Get the current player's move
        int move = get_move(&players[turn]);

        // Reveal the card at the player's move
        board[move / N - 1][move % M - 1].number = 0;
        board[move / N - 1][move % M - 1].suit = ' ';

        // Print the game board
        print_board();

        // Check if the player has matched two cards
        int matched = 0;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (board[i][j].number == 0) {
                    if (matched == 0) {
                        matched = 1;
                        players[turn].score++;
                    } else if (cards_match(board[i][j], board[i][j - 1])) {
                        matched = 0;
                        players[turn].score++;
                    } else {
                        matched = 0;
                    }
                }
            }
        }

        // Check if the game is over
        int game_over = 1;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (board[i][j].number != 0) {
                    game_over = 0;
                }
            }
        }

        // Print the players' scores
        printf("%s: %d\n", players[0].name, players[0].score);
        printf("%s: %d\n", players[1].name, players[1].score);

        // Check if the game is over
        if (game_over) {
            break;
        }

        // Switch to the other player
        turn = (turn + 1) % 2;
    }

    // Print the game winner
    if (players[0].score > players[1].score) {
        printf("%s wins!\n", players[0].name);
    } else if (players[0].score < players[1].score) {
        printf("%s wins!\n", players[1].name);
    } else {
        printf("Tie!\n");
    }
}

int main() {
    // Play the game
    play_game();

    return 0;
}