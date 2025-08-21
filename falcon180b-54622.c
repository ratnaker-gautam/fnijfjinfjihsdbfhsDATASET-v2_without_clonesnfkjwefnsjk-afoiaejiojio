//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CARDS 100
#define MAX_NUMBERS 75

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a bingo card
void print_card(int card[5][5]) {
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to initialize a bingo card with random numbers
void init_card(int card[5][5]) {
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            card[i][j] = rand_num(1, MAX_NUMBERS);
        }
    }
}

// Function to check if a player has won
int check_win(int card[5][5], int num) {
    for(int i = 0; i < 5; i++) {
        for(int j = 0; j < 5; j++) {
            if(card[i][j] == num) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to generate a random bingo card
int main() {
    srand(time(NULL));

    int players[MAX_PLAYERS];
    int cards[MAX_PLAYERS][5][5];
    int num_players = 0;

    // Initialize the players
    for(int i = 0; i < MAX_PLAYERS; i++) {
        players[i] = i + 1;
        num_players++;
    }

    // Print the players
    printf("Players:\n");
    for(int i = 0; i < num_players; i++) {
        printf("%d ", players[i]);
    }
    printf("\n");

    // Initialize the bingo cards
    for(int i = 0; i < num_players; i++) {
        init_card(cards[i]);
    }

    // Print the bingo cards
    printf("Bingo cards:\n");
    for(int i = 0; i < num_players; i++) {
        print_card(cards[i]);
    }

    // Start the game
    int num;
    int winner = 0;

    while(winner == 0) {
        num = rand_num(1, MAX_NUMBERS);
        printf("Number called: %d\n", num);

        // Check for a winner
        for(int i = 0; i < num_players; i++) {
            if(check_win(cards[i], num)) {
                winner = i + 1;
                break;
            }
        }
    }

    // Print the winner
    printf("Winner: Player %d\n", winner);

    return 0;
}