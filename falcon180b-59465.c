//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a bingo card
void print_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a bingo card is a winner
int check_win(int card[5][5]) {
    int wins[8][5] = {{0, 1, 2, 3, 4}, {4, 3, 2, 1, 0}, {2, 4, 0, 1, 3}, {1, 0, 3, 4, 2}, {3, 2, 1, 0, 4}, {1, 2, 3, 0, 4}, {0, 4, 1, 2, 3}, {3, 1, 4, 2, 0}};
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int match = 1;
        for (int j = 0; j < 5; j++) {
            if (card[wins[i][j]/5][wins[i][j]%5]!= j+1) {
                match = 0;
                break;
            }
        }
        if (match) {
            count++;
        }
    }
    return count;
}

// Function to generate a random bingo card
void generate_card(int card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card[i][j] = rand_range(1, 15);
        }
    }
}

int main() {
    srand(time(NULL));
    int card[5][5];
    generate_card(card);
    printf("Your bingo card:\n");
    print_card(card);
    int win_count = check_win(card);
    if (win_count > 0) {
        printf("Congratulations! You have %d wins!\n", win_count);
    } else {
        printf("Sorry, you didn't win this time.\n");
    }
    return 0;
}