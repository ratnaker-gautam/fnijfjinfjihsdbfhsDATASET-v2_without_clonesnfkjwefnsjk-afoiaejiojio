//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_COLS 5
#define NUM_ROWS 5
#define NUM_NUMS 75
#define NUM_SELECTIONS 25

typedef struct {
    int nums[NUM_NUMS];
    int selected[NUM_SELECTIONS];
    int num_selected;
} Card;

void init_card(Card *card) {
    int i;
    for (i = 0; i < NUM_NUMS; i++) {
        card->nums[i] = i + 1;
    }
    card->num_selected = 0;
}

void shuffle_card(Card *card) {
    int i, j, tmp;
    for (i = 0; i < NUM_NUMS; i++) {
        j = rand() % NUM_NUMS;
        tmp = card->nums[i];
        card->nums[i] = card->nums[j];
        card->nums[j] = tmp;
    }
}

void select_num(Card *card, int num) {
    int i;
    for (i = 0; i < NUM_NUMS; i++) {
        if (card->nums[i] == num) {
            card->selected[card->num_selected++] = i;
            break;
        }
    }
}

int check_card(Card *card) {
    int i, j, k, bingo;
    int rows[NUM_ROWS], cols[NUM_COLS], diag1, diag2;
    for (i = 0; i < NUM_ROWS; i++) rows[i] = 0;
    for (i = 0; i < NUM_COLS; i++) cols[i] = 0;
    diag1 = diag2 = 0;
    for (i = 0; i < NUM_SELECTIONS; i++) {
        j = card->selected[i] / NUM_ROWS;
        k = card->selected[i] % NUM_ROWS;
        rows[j]++;
        cols[k]++;
        if (j == k) diag1++;
        if (j + k == NUM_ROWS - 1) diag2++;
    }
    bingo = 0;
    for (i = 0; i < NUM_ROWS; i++) if (rows[i] == NUM_ROWS) bingo = 1;
    for (i = 0; i < NUM_COLS; i++) if (cols[i] == NUM_ROWS) bingo = 1;
    if (diag1 == NUM_ROWS || diag2 == NUM_ROWS) bingo = 1;
    return bingo;
}

int main() {
    Card card;
    int i, j, k, num, bingo;
    srand(time(NULL));
    init_card(&card);
    shuffle_card(&card);
    printf("Your Bingo card:\n");
    for (i = 0; i < NUM_ROWS; i++) {
        for (j = 0; j < NUM_COLS; j++) {
            printf("%2d ", card.nums[i * NUM_COLS + j]);
        }
        printf("\n");
    }
    printf("\n");
    bingo = 0;
    while (!bingo) {
        printf("Enter a number: ");
        scanf("%d", &num);
        select_num(&card, num);
        printf("Your card now:\n");
        for (i = 0; i < NUM_ROWS; i++) {
            for (j = 0; j < NUM_COLS; j++) {
                k = i * NUM_COLS + j;
                printf("%2d ", card.nums[k]);
                if (card.selected[card.num_selected - 1] == k) {
                    printf("*");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("\n");
        bingo = check_card(&card);
    }
    printf("Bingo!\n");
    return 0;
}