//GPT-4o-mini DATASET v1.0 Category: GPS Navigation Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PLAYERS 10
#define MAP_SIZE 20

typedef struct {
    int id;
    char name[30];
    int x, y; // Player coordinates
    int destinationX, destinationY;
    int reachedDestination;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int playerCount;
} Game;

void initGame(Game *game) {
    game->playerCount = 0;
}

void addPlayer(Game *game, const char *name) {
    if (game->playerCount < MAX_PLAYERS) {
        Player newPlayer;
        newPlayer.id = game->playerCount;
        strcpy(newPlayer.name, name);
        newPlayer.x = rand() % MAP_SIZE;
        newPlayer.y = rand() % MAP_SIZE;
        newPlayer.reachedDestination = 0;
        newPlayer.destinationX = rand() % MAP_SIZE;
        newPlayer.destinationY = rand() % MAP_SIZE;
        game->players[game->playerCount++] = newPlayer;
        printf("Player %s joined the game!\n", newPlayer.name);
    } else {
        printf("Maximum player limit reached!\n");
    }
}

void displayPlayers(Game *game) {
    printf("\nCurrent Players:\n");
    for (int i = 0; i < game->playerCount; ++i) {
        Player *p = &game->players[i];
        printf("ID: %d, Name: %s, Position: (%d, %d), Destination: (%d, %d), Reached: %s\n",
               p->id, p->name, p->x, p->y,
               p->destinationX, p->destinationY,
               p->reachedDestination ? "Yes" : "No");
    }
}

void movePlayer(Player *player) {
    if (!player->reachedDestination) {
        if (player->x < player->destinationX) player->x++;
        else if (player->x > player->destinationX) player->x--;

        if (player->y < player->destinationY) player->y++;
        else if (player->y > player->destinationY) player->y--;

        if (player->x == player->destinationX && player->y == player->destinationY) {
            player->reachedDestination = 1;
            printf("Player %s has reached their destination!\n", player->name);
        }
    }
}

void simulateGame(Game *game) {
    while (1) {
        displayPlayers(game);
        for (int i = 0; i < game->playerCount; ++i) {
            movePlayer(&game->players[i]);
        }
        sleep(1); // Simulate time passing
    }
}

int main() {
    srand(time(NULL));
    Game game;
    initGame(&game);
    
    char name[30];
    while (game.playerCount < MAX_PLAYERS) {
        printf("Enter player name (%d/%d): ", game.playerCount + 1, MAX_PLAYERS);
        fgets(name, sizeof(name), stdin);
        name[strcspn(name, "\n")] = 0; // Remove the newline character
        if (strlen(name) > 0) {
            addPlayer(&game, name);
        } else {
            printf("Name cannot be empty. Please try again.\n");
        }
    }

    printf("All players have joined. Starting the simulation...\n");
    simulateGame(&game);
    
    return 0;
}