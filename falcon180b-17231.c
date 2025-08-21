//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: retro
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
    // Initialize random seed
    srand(time(NULL));

    // Define bingo card
    char card[5][5] = {
        {'B', 'I', 'N', 'G', 'O'},
        {'I', 'N', 'G', 'O', 'B'},
        {'G', 'O', 'B', 'I', 'N'},
        {'O', 'B', 'I', 'N', 'G'},
        {'N', 'G', 'B', 'I', 'O'}
    };

    // Define numbers to call
    int numbers[75] = {0};
    for (int i = 1; i <= 75; i++) {
        numbers[i - 1] = i;
    }

    // Shuffle numbers
    for (int i = 0; i < 75; i++) {
        int j = rand() % 75;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Call numbers
    int player_wins = 0;
    for (int i = 0; i < 75; i++) {
        printf("Calling number %d\n", numbers[i]);
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (card[j][k] == numbers[i] % 16 + 1) {
                    card[j][k] = 'X';
                }
            }
        }
        print_bingo_card(card);
        if (check_win(card)) {
            printf("Player wins!\n");
            player_wins = 1;
            break;
        }
    }

    // Print final card
    if (!player_wins) {
        printf("No winner.\n");
    }
    print_bingo_card(card);

    return 0;
}

int check_win(char card[5][5]) {
    for (int i = 0; i < 5; i++) {
        if (card[i][0] == card[i][1] && card[i][1] == card[i][2] && card[i][2] == card[i][3] && card[i][3] == card[i][4]) {
            return 1;
        }
        if (card[0][i] == card[1][i] && card[1][i] == card[2][i] && card[2][i] == card[3][i] && card[3][i] == card[4][i]) {
            return 1;
        }
    }
    if (card[0][0] == card[1][1] && card[1][1] == card[2][2] && card[2][2] == card[3][3] && card[3][3] == card[4][4]) {
        return 1;
    }
    if (card[0][4] == card[1][3] && card[1][3] == card[2][2] && card[2][2] == card[3][1] && card[3][1] == card[4][0]) {
        return 1;
    }
    return 0;
}