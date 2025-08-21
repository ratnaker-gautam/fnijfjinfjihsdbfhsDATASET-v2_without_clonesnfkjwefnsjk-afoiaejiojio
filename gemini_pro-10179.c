//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_ALIEN_TYPES 3

typedef struct {
    char name[32];
    int health;
    int attack;
    int defense;
} Player;

typedef struct {
    char name[32];
    int health;
    int attack;
    int defense;
} Alien;

typedef struct {
    Player players[MAX_PLAYERS];
    Alien aliens[MAX_ALIEN_TYPES];
    int numPlayers;
    int numAliens;
} Game;

void createPlayer(Game *game, char *name, int health, int attack, int defense) {
    strcpy(game->players[game->numPlayers].name, name);
    game->players[game->numPlayers].health = health;
    game->players[game->numPlayers].attack = attack;
    game->players[game->numPlayers].defense = defense;
    game->numPlayers++;
}

void createAlien(Game *game, char *name, int health, int attack, int defense) {
    strcpy(game->aliens[game->numAliens].name, name);
    game->aliens[game->numAliens].health = health;
    game->aliens[game->numAliens].attack = attack;
    game->aliens[game->numAliens].defense = defense;
    game->numAliens++;
}

void printGame(Game *game) {
    printf("Players:\n");
    for (int i = 0; i < game->numPlayers; i++) {
        printf("%s: %d health, %d attack, %d defense\n", game->players[i].name, game->players[i].health, game->players[i].attack, game->players[i].defense);
    }
    printf("Aliens:\n");
    for (int i = 0; i < game->numAliens; i++) {
        printf("%s: %d health, %d attack, %d defense\n", game->aliens[i].name, game->aliens[i].health, game->aliens[i].attack, game->aliens[i].defense);
    }
}

int main() {
    // Create a new game
    Game game;
    game.numPlayers = 0;
    game.numAliens = 0;

    // Create some players
    createPlayer(&game, "Player 1", 100, 10, 5);
    createPlayer(&game, "Player 2", 100, 10, 5);
    createPlayer(&game, "Player 3", 100, 10, 5);
    createPlayer(&game, "Player 4", 100, 10, 5);

    // Create some aliens
    createAlien(&game, "Alien 1", 100, 10, 5);
    createAlien(&game, "Alien 2", 100, 10, 5);
    createAlien(&game, "Alien 3", 100, 10, 5);

    // Print the game
    printGame(&game);

    return 0;
}