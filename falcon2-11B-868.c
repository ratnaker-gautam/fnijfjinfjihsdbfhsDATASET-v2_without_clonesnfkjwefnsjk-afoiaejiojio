//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// Function to deal the initial cards
void dealCards(int numPlayers) {
    // Deal two cards to each player
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d receives:\n", i + 1);
        printf("  2 of hearts\n  2 of diamonds\n", i + 1);
        printf("  2 of clubs\n  2 of spades\n", i + 1);
    }
}

// Function to show the cards
void showCards(int numPlayers) {
    // Show all the cards
    printf("All cards:\n");
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d receives:\n", i + 1);
        printf("  2 of hearts\n  2 of diamonds\n", i + 1);
        printf("  2 of clubs\n  2 of spades\n", i + 1);
    }
}

// Function to calculate the score
int calculateScore(int numPlayers, int* scores) {
    // Calculate the score for each player
    int score[numPlayers];
    for (int i = 0; i < numPlayers; i++) {
        score[i] = 0;
    }

    // Count the number of aces in each player's hand
    for (int i = 0; i < numPlayers; i++) {
        if (scores[i] == 1) {
            score[i]++;
        }
    }

    // Calculate the score based on the number of aces
    for (int i = 0; i < numPlayers; i++) {
        score[i] *= 2;
    }

    // Return the total score
    return score[0] + score[1] + score[2];
}

int main() {
    // Number of players
    int numPlayers = 3;

    // Deal the cards
    dealCards(numPlayers);

    // Show the cards
    showCards(numPlayers);

    // Calculate the score
    int scores[numPlayers];
    scores[0] = 1;
    scores[1] = 1;
    scores[2] = 1;
    int totalScore = calculateScore(numPlayers, scores);

    // Print the score
    printf("Total score: %d\n", totalScore);

    return 0;
}