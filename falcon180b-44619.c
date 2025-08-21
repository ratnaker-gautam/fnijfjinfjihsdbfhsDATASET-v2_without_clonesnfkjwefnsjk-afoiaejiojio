//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_ITEMS 100
#define MAX_SECONDS 10

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    char name[20];
    int price;
} Item;

Player players[MAX_PLAYERS];
Item items[MAX_ITEMS];
int num_players = 0;
int num_items = 0;

void init_players() {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
    }
}

void init_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].price = rand() % 100;
    }
}

void add_player(char *name) {
    if (num_players < MAX_PLAYERS) {
        strcpy(players[num_players].name, name);
        num_players++;
    } else {
        printf("Maximum number of players reached.\n");
    }
}

void add_item(char *name, int price) {
    if (num_items < MAX_ITEMS) {
        strcpy(items[num_items].name, name);
        items[num_items].price = price;
        num_items++;
    } else {
        printf("Maximum number of items reached.\n");
    }
}

void *player_thread(void *arg) {
    int player_id = (int) arg;
    char input[100];
    while (1) {
        printf("Player %d, enter your action (buy/score): ", player_id);
        scanf("%s", input);
        if (strcmp(input, "buy") == 0) {
            int item_id;
            printf("Enter the item ID you want to buy: ");
            scanf("%d", &item_id);
            if (item_id >= 0 && item_id < num_items) {
                if (players[player_id].score >= items[item_id].price) {
                    players[player_id].score -= items[item_id].price;
                    printf("Player %d bought item %s for %d points.\n", player_id, items[item_id].name, items[item_id].price);
                } else {
                    printf("Player %d does not have enough points to buy item %s.\n", player_id, items[item_id].name);
                }
            } else {
                printf("Invalid item ID.\n");
            }
        } else if (strcmp(input, "score") == 0) {
            printf("Player %d's current score: %d\n", player_id, players[player_id].score);
        } else {
            printf("Invalid action.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    init_players();
    init_items();

    int num_threads = 0;
    pthread_t threads[MAX_PLAYERS];

    while (num_players < MAX_PLAYERS) {
        char name[20];
        printf("Enter player name: ");
        scanf("%s", name);
        add_player(name);
        num_threads++;
        pthread_create(&threads[num_threads - 1], NULL, player_thread, (void *) num_threads - 1);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}