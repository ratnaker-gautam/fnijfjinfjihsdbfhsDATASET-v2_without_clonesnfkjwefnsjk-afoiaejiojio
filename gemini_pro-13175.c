//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the maximum number of players
#define MAX_PLAYERS 4

// Define the structure of a player
typedef struct {
    char name[20];
    int score;
    int subnet_mask;
    int num_hosts;
    int num_subnets;
} player;

// Define the structure of the game
typedef struct {
    int num_players;
    player players[MAX_PLAYERS];
} game;

// Create a new game
game* create_game() {
    game* g = malloc(sizeof(game));
    g->num_players = 0;
    return g;
}

// Add a player to the game
void add_player(game* g, char* name) {
    if (g->num_players < MAX_PLAYERS) {
        strcpy(g->players[g->num_players].name, name);
        g->players[g->num_players].score = 0;
        g->players[g->num_players].subnet_mask = 0;
        g->players[g->num_players].num_hosts = 0;
        g->players[g->num_players].num_subnets = 0;
        g->num_players++;
    }
}

// Start the game
void start_game(game* g) {
    // Get the IP address and subnet mask from each player
    for (int i = 0; i < g->num_players; i++) {
        printf("Player %s, enter your IP address: ", g->players[i].name);
        scanf("%s", g->players[i].name);
        printf("Player %s, enter your subnet mask: ", g->players[i].name);
        scanf("%d", &g->players[i].subnet_mask);
    }

    // Calculate the number of hosts and subnets for each player
    for (int i = 0; i < g->num_players; i++) {
        g->players[i].num_hosts = pow(2, 32 - g->players[i].subnet_mask) - 2;
        g->players[i].num_subnets = pow(2, g->players[i].subnet_mask);
    }

    // Display the results
    printf("\nResults:\n");
    for (int i = 0; i < g->num_players; i++) {
        printf("Player %s:\n", g->players[i].name);
        printf("  IP address: %s\n", g->players[i].name);
        printf("  Subnet mask: %d\n", g->players[i].subnet_mask);
        printf("  Number of hosts: %d\n", g->players[i].num_hosts);
        printf("  Number of subnets: %d\n", g->players[i].num_subnets);
    }
}

// Free the memory allocated for the game
void free_game(game* g) {
    free(g);
}

// Main function
int main() {
    // Create a new game
    game* g = create_game();

    // Add players to the game
    add_player(g, "Player 1");
    add_player(g, "Player 2");
    add_player(g, "Player 3");
    add_player(g, "Player 4");

    // Start the game
    start_game(g);

    // Free the memory allocated for the game
    free_game(g);

    return 0;
}