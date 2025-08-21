//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define MAX_PLAYERS 4
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    int id;
    char name[20];
    int status; // 0: off, 1: on
} Device;

Device devices[MAX_DEVICES];
int num_devices = 0;

pthread_mutex_t device_lock;

void *player_interaction(void *arg) {
    int player_id = *(int *)arg;
    char message[MAX_MESSAGE_LENGTH];
    
    while (1) {
        printf("Player %d, send command (e.g., ON LivingRoom, OFF Kitchen, STATUS): ", player_id);
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        
        if (strncmp(message, "ON", 2) == 0) {
            char device_name[20];
            sscanf(message + 3, "%s", device_name);
            pthread_mutex_lock(&device_lock);
            for (int i = 0; i < num_devices; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    devices[i].status = 1;
                    printf("Player %d turned ON %s\n", player_id, devices[i].name);
                }
            }
            pthread_mutex_unlock(&device_lock);
        }
        else if (strncmp(message, "OFF", 3) == 0) {
            char device_name[20];
            sscanf(message + 4, "%s", device_name);
            pthread_mutex_lock(&device_lock);
            for (int i = 0; i < num_devices; i++) {
                if (strcmp(devices[i].name, device_name) == 0) {
                    devices[i].status = 0;
                    printf("Player %d turned OFF %s\n", player_id, devices[i].name);
                }
            }
            pthread_mutex_unlock(&device_lock);
        }
        else if (strncmp(message, "STATUS", 6) == 0) {
            pthread_mutex_lock(&device_lock);
            printf("Device Status:\n");
            for (int i = 0; i < num_devices; i++) {
                printf("%s: %s\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            }
            pthread_mutex_unlock(&device_lock);
        }
        else {
            printf("Invalid command. Use ON, OFF or STATUS\n");
        }
    }
    return NULL;
}

void initialize_devices() {
    strcpy(devices[num_devices].name, "LivingRoom");
    devices[num_devices++].status = 0;
    
    strcpy(devices[num_devices].name, "Kitchen");
    devices[num_devices++].status = 0;
    
    strcpy(devices[num_devices].name, "Bedroom");
    devices[num_devices++].status = 0;

    strcpy(devices[num_devices].name, "Bathroom");
    devices[num_devices++].status = 0;

    strcpy(devices[num_devices].name, "Garage");
    devices[num_devices++].status = 0;
}

int main() {
    pthread_t players[MAX_PLAYERS];
    int player_ids[MAX_PLAYERS];

    pthread_mutex_init(&device_lock, NULL);
    initialize_devices();

    for (int i = 0; i < MAX_PLAYERS; i++) {
        player_ids[i] = i + 1; // Player IDs from 1 to MAX_PLAYERS
        pthread_create(&players[i], NULL, player_interaction, &player_ids[i]);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    pthread_mutex_destroy(&device_lock);
    return 0;
}