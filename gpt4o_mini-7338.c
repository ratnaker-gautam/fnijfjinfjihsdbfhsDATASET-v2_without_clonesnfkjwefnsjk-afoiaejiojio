//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_TASKS 10
#define MAX_PLAYERS 4

typedef struct {
    char name[20];
    int taskCount;
    char tasks[MAX_TASKS][30];
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int playerCount;
} Game;

void addPlayer(Game *game, char *playerName) {
    if (game->playerCount >= MAX_PLAYERS) {
        printf("Maximum number of players reached.\n");
        return;
    }
    strcpy(game->players[game->playerCount].name, playerName);
    game->players[game->playerCount].taskCount = 0;
    game->playerCount++;
    printf("Player %s added!\n", playerName);
}

void addTask(Game *game, int playerIndex, char *task) {
    if (playerIndex < 0 || playerIndex >= game->playerCount) {
        printf("Invalid player index.\n");
        return;
    }
    if (game->players[playerIndex].taskCount >= MAX_TASKS) {
        printf("Maximum number of tasks for player %s reached.\n", game->players[playerIndex].name);
        return;
    }
    strcpy(game->players[playerIndex].tasks[game->players[playerIndex].taskCount], task);
    game->players[playerIndex].taskCount++;
    printf("Task \"%s\" added for player %s!\n", task, game->players[playerIndex].name);
}

void executeTasks(Game *game) {
    for (int i = 0; i < game->playerCount; i++) {
        printf("\nExecuting tasks for player %s:\n", game->players[i].name);
        for (int j = 0; j < game->players[i].taskCount; j++) {
            printf("Executing: %s...\n", game->players[i].tasks[j]);
            sleep(1); // Simulate task execution time
            printf("Task \"%s\" completed!\n", game->players[i].tasks[j]);
        }
        game->players[i].taskCount = 0; // Reset tasks after execution
    }
}

void printGameState(Game *game) {
    printf("\nCurrent Game State:\n");
    for (int i = 0; i < game->playerCount; i++) {
        printf("Player: %s\n", game->players[i].name);
        printf("Tasks: ");
        for (int j = 0; j < game->players[i].taskCount; j++) {
            printf("%s ", game->players[i].tasks[j]);
        }
        printf("\n");
    }
}

int main() {
    Game game;
    game.playerCount = 0;

    addPlayer(&game, "Warrior");
    addPlayer(&game, "Mage");
    addPlayer(&game, "Rogue");
    addPlayer(&game, "Paladin");

    addTask(&game, 0, "Attack Monster");
    addTask(&game, 1, "Cast Fireball");
    addTask(&game, 2, "Steal Gold");
    addTask(&game, 3, "Heal Ally");
    
    printGameState(&game);

    executeTasks(&game);

    return 0;
}