//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char *name;
    int hand[7];
} player;

void deal_card(player *p) {
    int i, j, card;
    for (i = 0; i < 5; i++) {
        card = rand() % 13 + 1;
        for (j = 0; j < i; j++) {
            if (p->hand[j] == card) {
                i--;
                break;
            }
        }
        p->hand[i] = card;
    }
}

int compare_hands(player *p1, player *p2) {
    int i;
    for (i = 0; i < 5; i++) {
        if (p1->hand[i] > p2->hand[i]) {
            return 1;
        } else if (p1->hand[i] < p2->hand[i]) {
            return -1;
        }
    }
    return 0;
}

void print_hand(player *p) {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%d ", p->hand[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    player p1, p2;
    p1.name = "Player 1";
    p2.name = "Player 2";
    deal_card(&p1);
    deal_card(&p2);
    print_hand(&p1);
    print_hand(&p2);
    if (compare_hands(&p1, &p2) == 1) {
        printf("%s wins!\n", p1.name);
    } else if (compare_hands(&p1, &p2) == -1) {
        printf("%s wins!\n", p2.name);
    } else {
        printf("Tie game.\n");
    }
    return 0;
}