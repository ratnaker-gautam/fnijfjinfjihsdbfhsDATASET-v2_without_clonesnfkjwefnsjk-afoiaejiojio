//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 50
#define LIGHTS_COUNT 2

typedef struct {
    char name[MAX_NAME_LENGTH];
    int lightStatus[LIGHTS_COUNT]; // 0 = OFF, 1 = ON
    pthread_mutex_t lock;
} Player;

Player players[MAX_PLAYERS];
int currentPlayer = 0;

void *controlLights(void *arg) {
    Player *player = (Player *)arg;
    char command[30];

    while (1) {
        printf("%s, enter command for lights (on/off <light_id> or exit): ", player->name);
        fgets(command, sizeof(command), stdin);
        
        if (strncmp(command, "exit", 4) == 0) {
            printf("%s has left the game.\n", player->name);
            pthread_exit(NULL);
        }

        int light_id;
        char action[10];

        if (sscanf(command, "%s %d", action, &light_id) == 2) {
            if (light_id < 1 || light_id > LIGHTS_COUNT) {
                printf("Invalid light ID! Please enter a value between 1 and %d.\n", LIGHTS_COUNT);
                continue;
            }

            pthread_mutex_lock(&player->lock);
            if (strcmp(action, "on") == 0) {
                player->lightStatus[light_id - 1] = 1;
                printf("%s turned ON light %d\n", player->name, light_id);
            } else if (strcmp(action, "off") == 0) {
                player->lightStatus[light_id - 1] = 0;
                printf("%s turned OFF light %d\n", player->name, light_id);
            } else {
                printf("Invalid action! Use 'on' or 'off'.\n");
            }
            pthread_mutex_unlock(&player->lock);
        } else {
            printf("Wrong command format! Use 'on/off <light_id>'.\n");
        }
    }
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    char playerName[MAX_NAME_LENGTH];

    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        fgets(playerName, sizeof(playerName), stdin);
        playerName[strcspn(playerName, "\n")] = 0; // remove newline

        strncpy(players[i].name, playerName, MAX_NAME_LENGTH);
        memset(players[i].lightStatus, 0, sizeof(players[i].lightStatus));
        pthread_mutex_init(&players[i].lock, NULL);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (pthread_create(&threads[i], NULL, controlLights, &players[i]) != 0) {
            fprintf(stderr, "Failed to create thread for %s\n", players[i].name);
            return 1;
        }
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_mutex_destroy(&players[i].lock);
    }

    return 0;
}