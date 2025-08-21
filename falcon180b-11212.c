//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_ITEMS 20
#define MAX_ROUNDS 10

struct player {
    char name[20];
    int score;
};

struct item {
    char name[20];
    int value;
};

struct player players[MAX_PLAYERS];
struct item items[MAX_ITEMS];

void initialize_players() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player ");
        sprintf(&players[i].name[7], "%d", i + 1);
        players[i].score = 0;
    }
}

void initialize_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "Item ");
        sprintf(&items[i].name[6], "%d", i + 1);
        items[i].value = rand() % 100 + 1;
    }
}

void print_item(struct item item) {
    printf("Name: %s\n", item.name);
    printf("Value: %d\n", item.value);
}

int main() {
    srand(time(NULL));
    initialize_players();
    initialize_items();

    for (int round = 1; round <= MAX_ROUNDS; round++) {
        printf("Round %d:\n", round);
        for (int i = 0; i < MAX_ITEMS; i++) {
            printf("Item %d: ", i + 1);
            print_item(items[i]);
        }

        for (int i = 0; i < MAX_PLAYERS; i++) {
            printf("Player %d's score: %d\n", i + 1, players[i].score);
        }
    }

    return 0;
}