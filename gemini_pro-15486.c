//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Sherlock's deduction skills
int deduce_hand_rank(int hand[5]) {
    // Elementary, my dear Watson!
    int ranks[13] = {0};
    for (int i = 0; i < 5; i++) {
        ranks[hand[i] - 1]++;
    }
    int rank_count = 0;
    int rank_value = -1;
    for (int i = 12; i >= 0; i--) {
        if (ranks[i] > 0) {
            rank_count++;
            rank_value = i + 1;
        }
    }
    if (rank_count == 5) return 1; // High card
    if (rank_count == 4) return 2; // One pair
    if (rank_count == 3 && ranks[rank_value - 1] == 3) return 3; // Three of a kind
    if (rank_count == 3 && ranks[rank_value - 1] == 2) return 4; // Two pair
    if (rank_count == 2 && ranks[rank_value - 1] == 4) return 5; // Four of a kind
    if (rank_count == 2 && ranks[rank_value - 1] == 3) return 6; // Full house
    if (rank_count == 1) return 7; // Straight
    if (rank_count == 1 && hand[4] - hand[0] == 4) return 8; // Straight flush
    return 9; // Royal flush
}

int main() {
    // The game is afoot!
    int deck[52] = {0};
    for (int i = 0; i < 52; i++) {
        deck[i] = i % 13 + 1;
    }

    // Shuffle the deck, Watson!
    for (int i = 0; i < 52; i++) {
        int j = rand() % 52;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }

    // Deal the cards, my dear Holmes!
    int hand1[5] = {0};
    int hand2[5] = {0};
    for (int i = 0; i < 5; i++) {
        hand1[i] = deck[i];
        hand2[i] = deck[5 + i];
    }

    // Deduce the ranks of the hands
    int rank1 = deduce_hand_rank(hand1);
    int rank2 = deduce_hand_rank(hand2);

    // Elementary, my dear Watson!
    if (rank1 > rank2) {
        printf("Holmes wins!\n");
    } else if (rank2 > rank1) {
        printf("Watson wins!\n");
    } else {
        printf("A draw!\n");
    }

    return 0;
}