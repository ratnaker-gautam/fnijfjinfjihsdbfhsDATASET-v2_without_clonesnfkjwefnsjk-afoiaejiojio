//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DRAGON_HOARD_MAX_GOLD 100
#define DRAGON_HOARD_MIN_GOLD 1

struct dragon_hoard {
    int gold;
};

void init_dragon_hoard(struct dragon_hoard *hoard) {
    hoard->gold = DRAGON_HOARD_MIN_GOLD;
}

void add_gold_to_hoard(struct dragon_hoard *hoard, int amount) {
    hoard->gold += amount;
    if (hoard->gold > DRAGON_HOARD_MAX_GOLD) {
        hoard->gold = DRAGON_HOARD_MAX_GOLD;
    }
}

int get_gold_from_hoard(struct dragon_hoard *hoard) {
    int amount = hoard->gold;
    hoard->gold -= amount;
    return amount;
}

void print_hoard(struct dragon_hoard *hoard) {
    printf("The dragon's hoard contains: %d gold coins\n", hoard->gold);
}

int main() {
    struct dragon_hoard hoard;
    init_dragon_hoard(&hoard);

    for (int i = 0; i < 10; i++) {
        int amount = get_random_number();
        if (amount > 0) {
            add_gold_to_hoard(&hoard, amount);
            print_hoard(&hoard);
        }
    }

    print_hoard(&hoard);

    return 0;
}

int get_random_number() {
    return rand() % 10 + 1;
}