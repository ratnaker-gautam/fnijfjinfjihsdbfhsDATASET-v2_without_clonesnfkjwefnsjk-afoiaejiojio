//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to print a BINGO card
void print_card(int card[5][5]) {
    int i, j;
    for(i=0; i<5; i++) {
        for(j=0; j<5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to generate a random BINGO card
void generate_card(int card[5][5]) {
    int i, j;
    srand(time(NULL));
    for(i=0; i<5; i++) {
        for(j=0; j<5; j++) {
            card[i][j] = rand() % 15 + 1;
        }
    }
}

// Function to check if a BINGO card is a winner
int check_winner(int card[5][5]) {
    int i, j, count=0;
    for(i=0; i<5; i++) {
        for(j=0; j<5; j++) {
            if(card[i][j] == 0) {
                count++;
            }
        }
    }
    if(count == 25) {
        return 1;
    } else {
        return 0;
    }
}

// Function to mark a number on a BINGO card
void mark_number(int card[5][5], int num) {
    int i, j;
    for(i=0; i<5; i++) {
        for(j=0; j<5; j++) {
            if(card[i][j] == num) {
                card[i][j] = 0;
            }
        }
    }
}

// Function to simulate a game of BINGO
int main() {
    int card1[5][5], card2[5][5], i, j, k, num, winner=0;
    printf("Welcome to BINGO Simulator!\n\n");
    generate_card(card1);
    generate_card(card2);
    print_card(card1);
    printf("\nPlayer 1's card:\n");
    print_card(card2);
    printf("\n\n");
    while(winner == 0) {
        printf("Enter a number between 1 and 15: ");
        scanf("%d", &num);
        mark_number(card1, num);
        mark_number(card2, num);
        if(check_winner(card1) == 1) {
            printf("\nPlayer 1 wins! Congratulations!\n");
            winner = 1;
        } else if(check_winner(card2) == 1) {
            printf("\nPlayer 2 wins! Congratulations!\n");
            winner = 1;
        }
    }
    return 0;
}