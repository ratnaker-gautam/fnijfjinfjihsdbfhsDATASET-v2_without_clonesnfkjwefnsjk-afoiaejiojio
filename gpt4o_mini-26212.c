//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 30

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int status; // 0: off, 1: on
} SmartDevice;

typedef struct {
    int playerID;
    char playerName[50];
    SmartDevice devices[MAX_DEVICES];
    int deviceCount;
} Player;

void initPlayer(Player *player, int id, const char *name) {
    player->playerID = id;
    strcpy(player->playerName, name);
    player->deviceCount = 0;
}

void addDevice(Player *player, const char *deviceName) {
    if (player->deviceCount < MAX_DEVICES) {
        strcpy(player->devices[player->deviceCount].name, deviceName);
        player->devices[player->deviceCount].status = 0; // Initially off
        player->deviceCount++;
        printf("%s added to %s's smart home.\n", deviceName, player->playerName);
    } else {
        printf("Maximum device limit reached for %s.\n", player->playerName);
    }
}

void toggleDevice(Player *player, const char *deviceName) {
    for (int i = 0; i < player->deviceCount; i++) {
        if (strcmp(player->devices[i].name, deviceName) == 0) {
            player->devices[i].status = !player->devices[i].status;
            printf("%s toggled %s. New status: %s\n",
                   player->playerName,
                   deviceName,
                   player->devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found for %s.\n", deviceName, player->playerName);
}

void displayDevices(Player *player) {
    printf("%s's Smart Devices:\n", player->playerName);
    for (int i = 0; i < player->deviceCount; i++) {
        printf("  %s - Status: %s\n",
               player->devices[i].name,
               player->devices[i].status ? "ON" : "OFF");
    }
}

void menu(Player *players, int playerCount) {
    char command[100];
    int playerId;

    while (1) {
        printf("\nEnter Player ID (0 to %d) or 'exit' to quit: ", playerCount - 1);
        scanf("%s", command);
        if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation.\n");
            break;
        }

        playerId = atoi(command);
        if (playerId < 0 || playerId >= playerCount) {
            printf("Invalid player ID. Try again.\n");
            continue;
        }

        Player *currentPlayer = &players[playerId];
        displayDevices(currentPlayer);

        printf("Commands: add <device_name>, toggle <device_name>, or show\n");
        printf("Enter command: ");
        scanf(" %[^\n]s", command);

        char *action = strtok(command, " ");
        char *deviceName = strtok(NULL, "\n");

        if (strcmp(action, "add") == 0 && deviceName) {
            addDevice(currentPlayer, deviceName);
        } else if (strcmp(action, "toggle") == 0 && deviceName) {
            toggleDevice(currentPlayer, deviceName);
        } else if (strcmp(action, "show") == 0) {
            displayDevices(currentPlayer);
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }
}

int main() {
    Player players[MAX_PLAYERS];

    // Initializing players
    initPlayer(&players[0], 0, "Alice");
    initPlayer(&players[1], 1, "Bob");
    initPlayer(&players[2], 2, "Charlie");
    initPlayer(&players[3], 3, "Diana");

    // Start the command menu
    menu(players, MAX_PLAYERS);

    return 0;
}