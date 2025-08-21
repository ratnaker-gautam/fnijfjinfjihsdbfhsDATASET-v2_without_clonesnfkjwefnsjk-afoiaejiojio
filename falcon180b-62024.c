//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PLAYERS 2
#define BAG_SIZE 10

typedef struct {
    int id;
    int bags[BAG_SIZE];
} Player;

void init_player(Player* player, int id) {
    player->id = id;
    for (int i = 0; i < BAG_SIZE; i++) {
        player->bags[i] = -1;
    }
}

void print_player(Player player) {
    printf("Player %d:\n", player.id);
    for (int i = 0; i < BAG_SIZE; i++) {
        if (player.bags[i]!= -1) {
            printf("%d ", player.bags[i]);
        } else {
            printf("- ");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Player players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        init_player(&players[i], i);
    }

    int num_bags = NUM_BAGS;
    int bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i] = i;
    }

    while (num_bags > 0) {
        int bag = bags[--num_bags];
        int player = rand() % NUM_PLAYERS;
        if (players[player].bags[bag] == -1) {
            players[player].bags[bag] = bag;
            printf("Bag %d assigned to Player %d\n", bag, player);
        } else {
            printf("Bag %d already assigned\n", bag);
        }
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        print_player(players[i]);
    }

    return 0;
}