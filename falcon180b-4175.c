//Falcon-180B DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define INITIAL_POPULATION 1000
#define FOOD_PER_TURN 10
#define WATER_PER_TURN 20
#define SHELTER_PER_TURN 30
#define HEALTH_DECREMENT_PER_TURN 5
#define MAX_HEALTH 100

typedef struct {
    char name[20];
    int health;
    int food;
    int water;
    int shelter;
} Player;

void initialize_players(Player players[], int num_players) {
    for (int i = 0; i < num_players; i++) {
        strcpy(players[i].name, "Player");
        players[i].health = MAX_HEALTH;
        players[i].food = 0;
        players[i].water = 0;
        players[i].shelter = 0;
    }
}

void print_player_stats(Player player) {
    printf("Name: %s\n", player.name);
    printf("Health: %d\n", player.health);
    printf("Food: %d\n", player.food);
    printf("Water: %d\n", player.water);
    printf("Shelter: %d\n", player.shelter);
}

void simulate_turn(Player player, int food_gathered, int water_gathered, int shelter_gathered) {
    player.food += food_gathered;
    player.water += water_gathered;
    player.shelter += shelter_gathered;

    if (player.food < 0) {
        player.health -= HEALTH_DECREMENT_PER_TURN;
        player.food = 0;
    } else if (player.water < 0) {
        player.health -= HEALTH_DECREMENT_PER_TURN;
        player.water = 0;
    } else if (player.shelter < 0) {
        player.health -= HEALTH_DECREMENT_PER_TURN;
        player.shelter = 0;
    }

    if (player.health <= 0) {
        printf("Player %s has died.\n", player.name);
        exit(1);
    }
}

int main() {
    srand(time(NULL));
    int num_players = rand() % MAX_PLAYERS + 1;
    Player players[MAX_PLAYERS];
    initialize_players(players, num_players);

    int food_gathered = 0;
    int water_gathered = 0;
    int shelter_gathered = 0;

    while (1) {
        for (int i = 0; i < num_players; i++) {
            printf("Player %s's turn:\n", players[i].name);
            food_gathered = rand() % FOOD_PER_TURN + 1;
            water_gathered = rand() % WATER_PER_TURN + 1;
            shelter_gathered = rand() % SHELTER_PER_TURN + 1;

            simulate_turn(players[i], food_gathered, water_gathered, shelter_gathered);

            print_player_stats(players[i]);
        }

        printf("\n");
        sleep(1);
    }

    return 0;
}