//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_OF_THREADS 4

// Global variables
int deck[52];
int player_1_score = 0;
int player_2_score = 0;

// Function to shuffle the deck
void shuffle_deck() {
    for (int i = 0; i < 52; i++) {
        deck[i] = i + 1;
    }
    srand(time(NULL));
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal the cards
void deal_cards() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 2; j++) {
            printf("%d ", deck[i * 2 + j]);
        }
        printf("\n");
    }
}

// Function to check for the winner
void check_winner() {
    if (player_1_score == 21) {
        printf("Player 1 wins!\n");
    } else if (player_2_score == 21) {
        printf("Player 2 wins!\n");
    } else if (player_1_score > 21) {
        printf("Player 1 busts!\n");
    } else if (player_2_score > 21) {
        printf("Player 2 busts!\n");
    } else if (player_1_score == player_2_score) {
        printf("It's a draw!\n");
    }
}

// Function to play the game
void* play_game(void* arg) {
    int player_id = *(int*)arg;
    int score = 0;
    int hit = 0;
    while (hit == 0) {
        printf("Player %d's turn:\n", player_id);
        printf("Enter your choice (1 - Hit, 2 - Stand): ");
        scanf("%d", &hit);
        if (hit == 1) {
            score += deck[rand() % 52];
            printf("You got a %d. Your score is now %d.\n", score, score);
        } else {
            printf("You chose to stand. Your score is %d.\n", score);
            break;
        }
    }
    if (score > 21) {
        score = 0;
    }
    player_1_score += score;
    if (player_id == 1) {
        printf("Player 1's score is %d\n", player_1_score);
    } else {
        printf("Player 2's score is %d\n", player_2_score);
    }
    pthread_exit(NULL);
}

// Function to start the game
void start_game() {
    pthread_t threads[NUM_OF_THREADS];
    int players[NUM_OF_THREADS] = {1, 2};
    shuffle_deck();
    for (int i = 0; i < NUM_OF_THREADS; i++) {
        pthread_create(&threads[i], NULL, play_game, &players[i]);
    }
    for (int i = 0; i < NUM_OF_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    check_winner();
}

int main() {
    start_game();
    return 0;
}