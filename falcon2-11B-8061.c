//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to shuffle the cards
void shuffleCards(int cards[], int n) {
    int j, temp;
    for (j = n - 1; j > 0; j--) {
        int r = rand() % (j + 1);
        temp = cards[j];
        cards[j] = cards[r];
        cards[r] = temp;
    }
}

// Function to deal cards
void dealCards(int cards[], int n) {
    for (int i = 0; i < n; i++) {
        printf("Player %d receives card %d: %d\n", i + 1, i + 1, cards[i]);
    }
}

// Function to compare two hands
int compareHands(int cards1[], int cards2[], int n) {
    int i;
    int count1 = 0, count2 = 0;
    for (i = 0; i < n; i++) {
        if (cards1[i] == cards2[i]) {
            count1++;
            count2++;
        }
    }
    if (count1 > count2) {
        return 1;
    } else if (count1 < count2) {
        return -1;
    } else {
        return 0;
    }
}

// Function to play the game
int playPokerGame(int cards1[], int cards2[], int n) {
    printf("Player 1: ");
    dealCards(cards1, n);
    printf("Player 2: ");
    dealCards(cards2, n);
    int result = compareHands(cards1, cards2, n);
    if (result == 1) {
        printf("Player 1 wins!\n");
    } else if (result == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }
    return 0;
}

int main() {
    int cards1[5], cards2[5];
    int n = sizeof(cards1) / sizeof(cards1[0]);
    shuffleCards(cards1, n);
    shuffleCards(cards2, n);
    playPokerGame(cards1, cards2, n);
    return 0;
}