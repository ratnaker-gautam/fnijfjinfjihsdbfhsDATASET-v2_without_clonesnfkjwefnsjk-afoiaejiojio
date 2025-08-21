//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 15
#define MAX_CARDS 5
#define MAX_TURNS 10

typedef struct {
    int num;
    int marked;
} card_t;

void generate_card(card_t* card) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        card[i].num = i + 1;
        card[i].marked = 0;
    }
}

void print_card(card_t* card) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        printf("%d ", card[i].num);
    }
    printf("\n");
}

void mark_card(card_t* card, int num) {
    int i;
    for (i = 0; i < MAX_NUM; i++) {
        if (card[i].num == num) {
            card[i].marked = 1;
            break;
        }
    }
}

void check_bingo(card_t* card) {
    int i, j;
    for (i = 0; i < MAX_NUM; i++) {
        if (card[i].marked) {
            for (j = i + 1; j < MAX_NUM; j++) {
                if (!card[j].marked) {
                    break;
                }
            }
            if (j == MAX_NUM) {
                printf("Bingo!\n");
                exit(0);
            }
        }
    }
}

int main() {
    card_t cards[MAX_CARDS][MAX_NUM];
    int i, j, k, num;
    srand(time(NULL));
    for (i = 0; i < MAX_CARDS; i++) {
        generate_card(cards[i]);
    }
    for (i = 0; i < MAX_TURNS; i++) {
        printf("Turn %d\n", i + 1);
        for (j = 0; j < MAX_CARDS; j++) {
            print_card(cards[j]);
        }
        printf("Enter number: ");
        scanf("%d", &num);
        for (k = 0; k < MAX_CARDS; k++) {
            mark_card(cards[k], num);
            check_bingo(cards[k]);
        }
    }
    printf("No bingo :(\n");
    return 0;
}