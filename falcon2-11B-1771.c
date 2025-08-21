//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ALIENS 10
#define MAX_WORDS 100

typedef struct {
    char name[MAX_WORDS];
    int health;
} Alien;

typedef struct {
    Alien aliens[MAX_ALIENS];
    int numAliens;
} Game;

Game createGame() {
    Game game;
    game.numAliens = 0;
    return game;
}

void addAlien(Game* game, const char* name, int health) {
    if (game->numAliens >= MAX_ALIENS) {
        printf("The game can only have %d aliens.\n", MAX_ALIENS);
        return;
    }
    strcpy(game->aliens[game->numAliens].name, name);
    game->aliens[game->numAliens].health = health;
    game->numAliens++;
}

void printAlien(const Alien* alien) {
    printf("Name: %s\nHealth: %d\n", alien->name, alien->health);
}

int main() {
    Game game = createGame();

    addAlien(&game, "Alien 1", 100);
    addAlien(&game, "Alien 2", 150);
    addAlien(&game, "Alien 3", 200);

    printf("Alien 1:\n");
    printAlien(&game.aliens[0]);

    printf("Alien 2:\n");
    printAlien(&game.aliens[1]);

    printf("Alien 3:\n");
    printAlien(&game.aliens[2]);

    return 0;
}