//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_bingo_card(char card[5][5]) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%c ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char bingo_card[5][5];

    // Initialize bingo card with random numbers
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            bingo_card[i][j] = rand() % 16 + 1;
        }
    }

    print_bingo_card(bingo_card);

    // Simulate bingo game
    int called_numbers[75];
    int num_called_numbers = 0;
    while (num_called_numbers < 75) {
        int num = rand() % 16 + 1;
        if (num == 0) {
            printf("BINGO!\n");
            break;
        }
        called_numbers[num_called_numbers++] = num;
    }

    // Check if bingo card has winning combination
    int win_combination = 0;
    for (int i = 0; i < 5; i++) {
        if (bingo_card[i][0] == called_numbers[i] &&
            bingo_card[i][1] == called_numbers[i+5] &&
            bingo_card[i][2] == called_numbers[i+10] &&
            bingo_card[i][3] == called_numbers[i+15] &&
            bingo_card[i][4] == called_numbers[i+20]) {
            win_combination = 1;
            break;
        }
    }

    if (win_combination) {
        printf("You won!\n");
    } else {
        printf("You lost.\n");
    }

    return 0;
}