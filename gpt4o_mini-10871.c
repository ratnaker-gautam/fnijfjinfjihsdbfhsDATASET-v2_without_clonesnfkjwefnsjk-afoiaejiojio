//GPT-4o-mini DATASET v1.0 Category: Classical Circuit Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define MAX_COMPONENTS 10

typedef struct {
    char name[20];
    char type[20]; // resistor, capacitor, inductor, etc.
    float value; // Ohms, Farads, Henrys
} Component;

typedef struct {
    Component components[MAX_COMPONENTS];
    int componentCount;
    int playerID;
} Player;

Player players[MAX_PLAYERS];
int turn = 0; // To keep track of whose turn it is
pthread_mutex_t lock;

void displayComponents(Player *player) {
    printf("Player %d's Circuit Components:\n", player->playerID);
    for (int i = 0; i < player->componentCount; i++) {
        printf("%d: %s (%s) - %f\n", i + 1, player->components[i].name, player->components[i].type, player->components[i].value);
    }
}

void addComponent(Player *player) {
    if (player->componentCount < MAX_COMPONENTS) {
        printf("Enter component name: ");
        scanf("%s", player->components[player->componentCount].name);
        printf("Enter component type (resistor, capacitor, inductor): ");
        scanf("%s", player->components[player->componentCount].type);
        printf("Enter component value: ");
        scanf("%f", &player->components[player->componentCount].value);
        player->componentCount++;
        printf("Component added!\n");
    } else {
        printf("Max components reached!\n");
    }
}

void* playerTurn(void* arg) {
    Player *player = (Player *) arg;

    while (1) {
        pthread_mutex_lock(&lock);
        if (turn == player->playerID) {
            printf("Player %d's turn.\n", player->playerID);
            displayComponents(player);
            addComponent(player);
            turn = (turn + 1) % MAX_PLAYERS; // Pass the turn
        }
        pthread_mutex_unlock(&lock);
        usleep(100000); // Yielding CPU to other threads
    }
}

int main() {
    pthread_t playersThreads[MAX_PLAYERS];
    pthread_mutex_init(&lock, NULL);

    // Initialize players
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].playerID = i;
        players[i].componentCount = 0;
        strcpy(players[i].components[i].name, ""); // Initialize name as empty
    }

    // Create player threads
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (pthread_create(&playersThreads[i], NULL, playerTurn, (void*)&players[i]) != 0) {
            printf("Error creating thread for Player %d\n", i);
            return -1;
        }
    }

    // Join threads (will never return due to infinite loop in playerTurn)
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(playersThreads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}