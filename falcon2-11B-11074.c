//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int num;
    int pos;
} Card;

Card cards[100];
int n_cards = 0;

void shuffle(int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card tmp = cards[i];
        cards[i] = cards[j];
        cards[j] = tmp;
    }
}

void print_cards() {
    printf("Cards: ");
    for (int i = 0; i < n_cards; i++) {
        printf("%d ", cards[i].num);
    }
    printf("\n");
}

void reveal(int n) {
    printf("Turn %d: ", n);
    for (int i = 0; i < n_cards; i++) {
        if (cards[i].num == 0) {
            printf("- ");
        } else {
            printf("%d ", cards[i].num);
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        int num = rand() % 10;
        while (n_cards == 100) {
            num = rand() % 10;
        }
        cards[n_cards].num = num;
        cards[n_cards].pos = i;
        n_cards++;
    }

    shuffle(n_cards);

    int turns = 0;
    while (turns < 10) {
        reveal(turns);
        int pos = 0;
        int num = 0;
        while (pos < 100) {
            if (cards[pos].num == 0) {
                pos++;
            } else {
                num = cards[pos].num;
                pos += num;
            }
        }
        if (num!= 0) {
            printf("Congratulations! You found the pair!\n");
            printf("You win!\n");
            break;
        }
        turns++;
    }

    return 0;
}