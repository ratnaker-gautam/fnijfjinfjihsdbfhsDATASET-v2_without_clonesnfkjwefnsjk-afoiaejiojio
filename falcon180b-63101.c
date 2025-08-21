//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROWS 5
#define MAX_COLS 5
#define MAX_CARDS 24

void print_card(int card)
{
    int row, col;

    row = card / MAX_COLS;
    col = card % MAX_COLS;

    printf(" %2d ", card + 1);
}

void print_bingo_card(int card[MAX_ROWS][MAX_COLS])
{
    int i, j;

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            print_card(card[i][j]);
        }
        printf("\n");
    }
}

void generate_bingo_card(int card[MAX_ROWS][MAX_COLS])
{
    int i, j, num;

    srand(time(NULL));

    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            do {
                num = rand() % MAX_CARDS + 1;
            } while (card[i][j] == num);

            card[i][j] = num;
        }
    }
}

int main()
{
    int bingo_card[MAX_ROWS][MAX_COLS];
    int i, j, k, count;
    int num;

    generate_bingo_card(bingo_card);

    printf("Your Bingo card:\n");
    print_bingo_card(bingo_card);

    printf("\n");

    while (1) {
        printf("Enter a number: ");
        scanf("%d", &num);

        if (num < 1 || num > MAX_CARDS) {
            printf("Invalid number.\n");
            continue;
        }

        for (i = 0; i < MAX_ROWS; i++) {
            for (j = 0; j < MAX_COLS; j++) {
                if (bingo_card[i][j] == num) {
                    bingo_card[i][j] = 0;
                    count++;
                }
            }
        }

        if (count == MAX_CARDS) {
            printf("Bingo! You win!\n");
            break;
        }
    }

    return 0;
}