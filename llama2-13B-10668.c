//LLAMA2-13B DATASET v1.0 Category: Game ; Style: curious
// Curious C Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GOLD 100
#define MAX_DRAGONS 5

typedef struct {
    int gold;
    int health;
} dragon_t;

dragon_t dragons[MAX_DRAGONS];

void init_dragons() {
    int i;
    for (i = 0; i < MAX_DRAGONS; i++) {
        dragons[i].gold = 10 + (rand() % 20);
        dragons[i].health = 100;
    }
}

void add_gold(int gold) {
    int i;
    for (i = 0; i < MAX_DRAGONS; i++) {
        if (dragons[i].gold + gold > dragons[i].health) {
            dragons[i].gold += gold;
            break;
        }
    }
}

void attack_dragon(int dragon_index) {
    int i;
    for (i = 0; i < MAX_DRAGONS; i++) {
        if (i != dragon_index) {
            dragons[i].health -= 10;
        }
    }
}

int main() {
    srand(time(NULL));
    init_dragons();

    while (1) {
        int gold = 10 + (rand() % 20);
        add_gold(gold);

        for (int i = 0; i < MAX_DRAGONS; i++) {
            if (dragons[i].gold > 0) {
                attack_dragon(i);
            }
        }

        if (dragons[0].health <= 0) {
            break;
        }
    }

    return 0;
}