//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to deal cards
void deal_cards(int *hand, int n) {
    for (int i = 0; i < n; i++) {
        hand[i] = rand() % 13 + 1;
    }
}

// Function to compare hands
int compare_hands(int *hand1, int *hand2) {
    int count1 = 0, count2 = 0;
    for (int i = 0; i < 5; i++) {
        if (hand1[i] == hand2[i]) {
            count1++;
            count2++;
        } else if (hand1[i] > hand2[i]) {
            count1++;
            count2 = 0;
        } else {
            count2++;
            count1 = 0;
        }
    }
    if (count1 == 5) {
        return 1;
    } else if (count2 == 5) {
        return -1;
    } else {
        return 0;
    }
}

// Function to play the game
int play_poker(int *hand1, int *hand2) {
    int score1 = 0, score2 = 0;
    int n = 5;
    for (int i = 0; i < n; i++) {
        score1 += hand1[i];
        score2 += hand2[i];
    }
    printf("Player 1 has: %d, %d, %d, %d, %d\n", hand1[0], hand1[1], hand1[2], hand1[3], hand1[4]);
    printf("Player 2 has: %d, %d, %d, %d, %d\n", hand2[0], hand2[1], hand2[2], hand2[3], hand2[4]);
    printf("Player 1's score: %d\n", score1);
    printf("Player 2's score: %d\n", score2);
    printf("Game over! Player %d wins!\n", compare_hands(hand1, hand2)? 1 : 2);
    return 0;
}

int main() {
    int hand1[5], hand2[5];
    deal_cards(hand1, 5);
    deal_cards(hand2, 5);
    play_poker(hand1, hand2);
    return 0;
}