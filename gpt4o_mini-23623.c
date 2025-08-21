//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_PLAYERS 4
#define DEVICE_NAME_LENGTH 20
#define COMMAND_LENGTH 50

typedef enum {
    UNKNOWN,
    LIGHT,
    THERMOSTAT,
    SECURITY_CAMERA
} DeviceType;

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    DeviceType type;
    int status; // 1 for ON, 0 for OFF
} Device;

typedef struct {
    int player_id;
    char command[COMMAND_LENGTH];
} PlayerCommand;

Device devices[MAX_DEVICES];
int deviceCount = 0;
pthread_mutex_t deviceMutex;

void initializeDevices() {
    strcpy(devices[0].name, "Living Room Light");
    devices[0].type = LIGHT;
    devices[0].status = 0; // OFF

    strcpy(devices[1].name, "Bedroom Thermostat");
    devices[1].type = THERMOSTAT;
    devices[1].status = 0; // OFF

    strcpy(devices[2].name, "Front Door Camera");
    devices[2].type = SECURITY_CAMERA;
    devices[2].status = 0; // OFF

    deviceCount = 3;
}

void executeCommand(int player_id, const char *command) {
    pthread_mutex_lock(&deviceMutex);

    char deviceName[DEVICE_NAME_LENGTH];
    char action[10];
    sscanf(command, "%s %s", action, deviceName);

    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            if (strcmp(action, "ON") == 0) {
                devices[i].status = 1;
                printf("Player %d turned ON %s\n", player_id, devices[i].name);
            } else if (strcmp(action, "OFF") == 0) {
                devices[i].status = 0;
                printf("Player %d turned OFF %s\n", player_id, devices[i].name);
            } else {
                printf("Player %d: Invalid command!\n", player_id);
            }
            break;
        }
    }

    pthread_mutex_unlock(&deviceMutex);
}

void *playerInteraction(void *arg) {
    PlayerCommand *playerCommand = (PlayerCommand *)arg;

    printf("Player %d, enter your command (e.g., ON Living Room Light): ", playerCommand->player_id);
    fgets(playerCommand->command, COMMAND_LENGTH, stdin);
    playerCommand->command[strcspn(playerCommand->command, "\n")] = 0; // Remove newline

    executeCommand(playerCommand->player_id, playerCommand->command);
    return NULL;
}

int main() {
    pthread_t players[MAX_PLAYERS];
    PlayerCommand playerCommands[MAX_PLAYERS];
    pthread_mutex_init(&deviceMutex, NULL);

    initializeDevices();

    for (int i = 0; i < MAX_PLAYERS; i++) {
        playerCommands[i].player_id = i + 1;
        if (pthread_create(&players[i], NULL, playerInteraction, (void *)&playerCommands[i])) {
            fprintf(stderr, "Error creating thread for Player %d\n", i + 1);
            return 1;
        }
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    pthread_mutex_destroy(&deviceMutex);
    printf("All player actions completed. Current device statuses:\n");
    
    for (int i = 0; i < deviceCount; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
    }

    return 0;
}