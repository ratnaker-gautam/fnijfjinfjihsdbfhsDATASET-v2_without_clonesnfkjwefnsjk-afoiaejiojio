//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the bingo card
#define CARD_SIZE 5

// Define the number of balls to draw
#define NUM_BALLS 75

// Define the number of players
#define NUM_PLAYERS 4

// Create a struct to represent a bingo card
typedef struct {
    int numbers[CARD_SIZE][CARD_SIZE];
    int marked[CARD_SIZE][CARD_SIZE];
} BingoCard;

// Create a struct to represent a player
typedef struct {
    BingoCard card;
    int score;
} Player;

// Create a function to initialize a bingo card
void initialize_card(BingoCard *card) {
    // Set all numbers to 0
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            card->numbers[i][j] = 0;
            card->marked[i][j] = 0;
        }
    }

    // Generate a random number for each cell
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            int number = rand() % NUM_BALLS + 1;
            card->numbers[i][j] = number;
        }
    }
}

// Create a function to mark a number on a bingo card
void mark_number(BingoCard *card, int number) {
    // Loop through the card and find the number
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->numbers[i][j] == number) {
                card->marked[i][j] = 1;
            }
        }
    }
}

// Create a function to check if a bingo card has won
int check_for_win(BingoCard *card) {
    // Check for horizontal wins
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->marked[i][j] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for vertical wins
    for (int i = 0; i < CARD_SIZE; i++) {
        int count = 0;
        for (int j = 0; j < CARD_SIZE; j++) {
            if (card->marked[j][i] == 1) {
                count++;
            }
        }
        if (count == CARD_SIZE) {
            return 1;
        }
    }

    // Check for diagonal wins
    int count1 = 0;
    int count2 = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
        if (card->marked[i][i] == 1) {
            count1++;
        }
        if (card->marked[i][CARD_SIZE - i - 1] == 1) {
            count2++;
        }
    }
    if (count1 == CARD_SIZE || count2 == CARD_SIZE) {
        return 1;
    }

    // No win
    return 0;
}

// Create a function to play a round of bingo
void play_round(Player *players, int num_players, int *ball_numbers) {
    // Draw a random ball
    int ball_number = rand() % NUM_BALLS + 1;
    ball_numbers[ball_number - 1] = 1;

    // Mark the number on each player's card
    for (int i = 0; i < num_players; i++) {
        mark_number(&players[i].card, ball_number);
    }

    // Check for winners
    for (int i = 0; i < num_players; i++) {
        if (check_for_win(&players[i].card)) {
            players[i].score++;
        }
    }
}

// Create a function to play a game of bingo
void play_game(Player *players, int num_players) {
    // Initialize the ball numbers
    int ball_numbers[NUM_BALLS];
    for (int i = 0; i < NUM_BALLS; i++) {
        ball_numbers[i] = 0;
    }

    // Play rounds until a player reaches the winning score
    while (1) {
        play_round(players, num_players, ball_numbers);

        // Check for winners
        int winning_player = -1;
        int winning_score = 0;
        for (int i = 0; i < num_players; i++) {
            if (players[i].score > winning_score) {
                winning_player = i;
                winning_score = players[i].score;
            }
        }

        if (winning_player != -1) {
            printf("Player %d wins!\n", winning_player + 1);
            break;
        }
    }
}

// Create a function to print a bingo card
void print_card(BingoCard *card) {
    for (int i = 0; i < CARD_SIZE; i++) {
        for (int j = 0; j < CARD_SIZE; j++) {
            printf("%d ", card->numbers[i][j]);
        }
        printf("\n");
    }
}

// Create a function to print a player's score
void print_score(Player *player) {
    printf("Player %d: %d\n", player->card.numbers[0][0], player->score);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the players
    Player players[NUM_PLAYERS];

    // Initialize the players' cards
    for (int i = 0; i < NUM_PLAYERS; i++) {
        initialize_card(&players[i].card);
    }

    // Play the game
    play_game(players, NUM_PLAYERS);

    // Print the winning player's score
    int winning_player = -1;
    int winning_score = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (players[i].score > winning_score) {
            winning_player = i;
            winning_score = players[i].score;
        }
    }

    print_score(&players[winning_player]);

    return 0;
}