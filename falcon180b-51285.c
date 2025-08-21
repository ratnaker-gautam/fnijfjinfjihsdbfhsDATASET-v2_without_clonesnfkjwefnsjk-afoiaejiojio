//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_NUMBERS 24

void generate_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            card[i][j] = rand() % MAX_NUMBERS + 1;
        }
    }
}

void print_card(int card[MAX_ROWS][MAX_COLS]) {
    int i, j;
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int card[MAX_ROWS][MAX_COLS];
    int player_card[MAX_ROWS][MAX_COLS];
    int i, j, k;
    char choice;
    int flag = 0;

    printf("Welcome to Surrealist Bingo!\n");

    generate_card(card);
    generate_card(player_card);

    while (1) {
        system("clear");
        printf("Your card:\n");
        print_card(player_card);
        printf("\n");

        if (flag == 0) {
            printf("Press's' to start the game or 'q' to quit.\n");
            scanf("%c", &choice);

            if (choice =='s') {
                flag = 1;
            } else if (choice == 'q') {
                exit(0);
            }
        }

        if (flag == 1) {
            printf("Computer's card:\n");
            print_card(card);
            printf("\n");

            for (i = 0; i < MAX_ROWS; i++) {
                for (j = 0; j < MAX_COLS; j++) {
                    if (player_card[i][j] == card[i][j]) {
                        player_card[i][j] = -1;
                    }
                }
            }

            for (i = 0; i < MAX_ROWS; i++) {
                for (j = 0; j < MAX_COLS; j++) {
                    if (player_card[i][j]!= -1) {
                        flag = 0;
                        break;
                    }
                }
                if (flag == 0) {
                    break;
                }
            }

            if (flag == 0) {
                printf("You win!\n");
                break;
            } else {
                printf("You lose.\n");
            }
        }
    }

    return 0;
}